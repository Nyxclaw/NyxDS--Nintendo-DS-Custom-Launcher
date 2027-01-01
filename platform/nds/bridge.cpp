#include "bridge.hpp"
#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif

namespace bridge {
namespace {
using namespace nyx;
using std::string_view;
#ifdef __NDS__
#define NYX_ROOT "fat:/NyxDS"
#else
// Host tests run in their own temporary card directory.
#define NYX_ROOT "NyxDS"
#endif
constexpr char catalogPath[] = NYX_ROOT "/catalog.tsv";
constexpr char current[] = NYX_ROOT "/user/overrides.tsv";
constexpr char backup[] = NYX_ROOT "/user/overrides.tsv.bak";
constexpr char temp[] = NYX_ROOT "/user/overrides.tsv.tmp";
constexpr char header[] = "NyxDS-stars-v1\tstar\n";

bool ensureDir(const char* path) {
    struct stat info{};
    if (stat(path,&info) == 0) return S_ISDIR(info.st_mode);
    if (errno != ENOENT) return false;
#ifdef _WIN32
    return _mkdir(path) == 0;
#else
    return mkdir(path,0777) == 0;
#endif
}

int readBlock(void* context, char* dst, int size) {
    auto* f = static_cast<FILE*>(context);
    int n = std::fread(dst,1,size,f);
    return std::ferror(f) ? -1 : n;
}

// The footer detects truncation even at a complete row boundary.
struct Digest {
    std::uint32_t value = 2166136261u;
    void add(string_view bytes) {
        for (unsigned char c : bytes) value = (value ^ c) * 16777619u;
    }
    void footer(char* out) const {
        std::snprintf(out,16,"End\t%08lx\n",static_cast<unsigned long>(value));
    }
};

enum class State { missing, invalid, failed, valid };
template<class Visit>
State readStars(const char* path, Digest& digest, Visit visit) {
    FILE* f = std::fopen(path,"rb");
    if (!f) return errno == ENOENT ? State::missing : State::failed;
    char row[maxLine+1];
    std::size_t used = 0;
    bool first = true;
    State state = State::invalid;
    for (int c; (c = std::fgetc(f)) != EOF;) {
        if (used == sizeof row) break;
        row[used++] = static_cast<char>(c);
        if (c != '\n') continue;
        string_view line(row,used);
        used = 0;
        if (first) {
            if (line != header) break;
            first = false;
            continue;
        }
        if (line.substr(0,4) == "End\t") {
            char expected[16];
            digest.footer(expected);
            if (line == expected && std::fgetc(f) == EOF) state = State::valid;
            break;
        }
        if (line.size() < 4 || line.size() > archive::pathLimit+3) break;
        auto key = line.substr(0,line.size()-3);
        const auto flag = line[line.size()-2];
        if (!validPath(key) || line[key.size()] != '\t' || (flag != '0' && flag != '1')) break;
        digest.add(line);
        if (!visit(key,flag == '1')) break;
    }
    if (std::ferror(f)) state = State::failed;
    if (std::fclose(f)) state = State::failed;
    return state;
}

bool discard(const char* path) {
    return std::remove(path) == 0 || errno == ENOENT;
}
} // namespace

void Store::load(archive::Inventory& data) {
    games = data.games;
    count = data.count;
    if (data.status == archive::Status::noCard) {
        blocked = true;
        banner = "SOLO LECTURA";
        return;
    }
    auto* scratch = data.matches; // Search starts only after loading preferences.
    if (auto* file = std::fopen(catalogPath,"rb")) {
        result = nyx::importCatalog(readBlock,file,games,count,scratch);
        std::fclose(file);
        if (result.error == nyx::Error::ok) {
            initial = result.matched ? "CATÁLOGO PC" : "PC SIN COINCIDENCIAS";
            banner = initial;
        }
    } else if (errno != ENOENT) result = {nyx::Error::read,0,0};
    for (int i = 0; i < count; ++i) base[i] = games[i].star;

    bool damaged = false;
    for (const char* path : {current, backup, temp}) {
        std::fill_n(scratch,count,0);
        Digest digest;
        auto state = readStars(path,digest,[&](string_view key, bool star) {
            auto* game = std::lower_bound(games,games+count,key,
                [](const nyx::Game& g, string_view p) { return g.path < p; });
            if (game != games+count && game->path == key) scratch[game-games] = star ? 2 : 1;
            return true;
        });
        if (state == State::missing) continue;
        if (state == State::failed) blocked = true;
        if (state != State::valid) {
            if (path != temp) damaged = true;
            problem = "Revisa preferencias DS";
            continue;
        }
        source = path;
        checksum = digest.value;
        for (int i = 0; i < count; ++i) {
            if (!scratch[i]) continue;
            local[i] = true;
            games[i].star = scratch[i] == 2;
        }
        struct stat info{};
        if (path != current) problem = "Copia recuperada";
        else if (stat(temp,&info) == 0) problem = "Guardado interrumpido";
        break;
    }
    if (damaged && !source) blocked = true;
    if (blocked) banner = "SOLO LECTURA";
}

bool Store::save(const nyx::Game& game, bool inherit, Step stop) {
    if (!ensureDir(NYX_ROOT) || !ensureDir(NYX_ROOT "/user")) return false;
    // Never truncate the only valid generation, including after a failed rename.
    if (source == temp) {
        if (!discard(current) || std::rename(temp,current)) return false;
        source = current;
    }
    if (stop == Step::prepared) return false;
    FILE* f = std::fopen(temp,"wb");
    if (!f) return false;
    Digest out;
    auto emit = [&](string_view key, bool star) {
        string_view flags = star ? "\t1\n" : "\t0\n";
        out.add(key);
        out.add(flags);
        return std::fwrite(key.data(),1,key.size(),f) == key.size() &&
               std::fwrite(flags.data(),1,flags.size(),f) == flags.size();
    };
    bool ok = stop != Step::opened && std::fputs(header,f) >= 0;
    if (ok && source) {
        // Stream through absent titles too. A partial inventory must not erase them.
        Digest old;
        auto state = readStars(source,old,[&](string_view key, bool star) {
            return key == game.path || emit(key,star);
        });
        ok = state == State::valid && old.value == checksum;
    }
    if (ok && !inherit) ok = emit(game.path,game.star);
    char footer[16];
    out.footer(footer);
    ok = ok && stop != Step::body && std::fputs(footer,f) >= 0 && !std::ferror(f);
    if (std::fclose(f) || !ok || stop == Step::closed) return false;

    auto verified = [&](const char* path) {
        Digest check;
        return readStars(path,check,[](string_view,bool){ return true; }) == State::valid &&
               check.value == out.value;
    };
    if (!verified(temp) || stop == Step::verified) return false;
    if (source == current && !discard(backup)) return false;
    if (source == backup && !discard(current)) return false;
    if (stop == Step::cleared) return false;
    if (source == current && std::rename(current,backup)) return false;
    if (stop == Step::rotated || std::rename(temp,current)) return false;
    // A successful rename alone is insufficient to announce a completed save.
    if (stop == Step::promoted || !verified(current)) return false;
    source = current;
    checksum = out.value;
    return true;
}

bool Store::change(const nyx::Game& game, bool inherit, Step stop) {
    local[&game-games] = !inherit;
    if (blocked || !save(game,inherit,stop)) {
        blocked = true;
        banner = "SOLO LECTURA";
        problem = "Cambio sin guardar";
        return false;
    }
    banner = inherit ? "VALOR DE PC" : "GUARDADO EN DS";
    problem = nullptr;
    return true;
}
} // namespace bridge
