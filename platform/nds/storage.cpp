#include "storage.hpp"
#include "search.hpp"
#include <algorithm>
#include <cerrno>
#include <cstring>
#include <sys/stat.h>

namespace archive {
using namespace nyx;
using std::string_view;

void Inventory::sort() {
    std::sort(games, games+count, [](const Game& a, const Game& b) { return a.path < b.path; });
    for (int i = 0; i < count; ++i) order[i] = i;
    std::sort(order, order+count, [&](int a, int b) { return titleLess(games[a], games[b]); });
}

namespace {
int inspect(const char* path, struct stat* info) {
#ifdef __NDS__
    return stat(path, info); // FAT has no symbolic links.
#else
    return lstat(path, info);
#endif
}

bool gamesFolder(string_view name) {
    if (name.size() != 6) return false;
    for (int i = 0; i < 6; ++i) if ((name[i] | 32) != "juegos"[i]) return false;
    return true;
}
}

bool available(const char* root, const Game& game) {
    char path[pathLimit+64];
    const auto n = std::strlen(root);
    if (n > 63 || game.path.size() > pathLimit || !validPath(game.path)) return false;
    std::memcpy(path, root, n);
    std::memcpy(path+n, game.path.data(), game.path.size());
    path[n+game.path.size()] = 0;
    struct stat info{};
    return inspect(path, &info) == 0 && S_ISREG(info.st_mode);
}

Scan::Scan(Inventory& target, const char* root) : data(target) {
    data.count = data.used = 0;
    data.status = Status::scanning;
    if (std::strlen(root) > 63 || !(dirs[0] = opendir(root))) {
        data.status = Status::noCard;
        return;
    }
    std::strcpy(path, root);
    lengths[0] = prefix = std::strlen(root);
    level = 0;
}

Scan::~Scan() {
    while (level >= 0) closedir(dirs[level--]);
}

void Scan::entry(const dirent& item) {
    string_view name(item.d_name);
    if (level == 0 && !gamesFolder(name)) return;
    if (name.empty() || name == "." || name == ".." || name.find_first_of("/\\:") != name.npos) return;
    int length = lengths[level];
    if (length-prefix + (level != 0) + name.size() > pathLimit) { partial = true; return; }
    if (level) path[length++] = '/';
    std::memcpy(path+length, name.data(), name.size());
    length += name.size();
    path[length] = 0;
    bool directory = item.d_type == DT_DIR;
    if (item.d_type == DT_UNKNOWN) {
        struct stat info{};
        if (inspect(path, &info)) { partial = true; return; }
        directory = S_ISDIR(info.st_mode);
        if (!directory && !S_ISREG(info.st_mode)) return;
    } else if (!directory && item.d_type != DT_REG) return;
    if (directory) {
        if (level == depthLimit) { partial = true; return; }
        DIR* child = opendir(path);
        if (!child) { partial = true; return; }
        found = true;
        dirs[++level] = child;
        lengths[level] = length;
    } else if (level && validPath(path+prefix)) {
        if (data.count == capacity) { partial = true; return; }
        char* saved = data.names + data.used;
        std::memcpy(saved, path+prefix, length-prefix+1);
        data.used += length-prefix+1;
        data.games[data.count++] = {saved};
    }
}

bool Scan::batch(int budget) {
    while (level >= 0 && budget-- > 0) {
        errno = 0;
        if (auto* item = readdir(dirs[level])) entry(*item);
        else {
            if (errno && errno != ENOENT) partial = true;
            closedir(dirs[level--]);
            if (level < 0) {
                data.sort();
                data.status = partial ? Status::incomplete : found ? Status::ready : Status::noFolder;
            }
        }
    }
    return level >= 0;
}
} // namespace archive
