#include "catalog.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

using namespace nyx;

static int readFile(void*, char* data, int capacity) {
    auto n = std::fread(data, 1, capacity, stdin);
    return std::ferror(stdin) ? -1 : static_cast<int>(n);
}

// Test adapter: first read a sorted inventory, then the exact catalog bytes.
// Each existing game starts with star=0 and hidden=1 to detect partial updates.
static int probe() {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
#endif
    std::vector<std::string> names;
    char line[2048];
    while (std::fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n') break;
        names.emplace_back(line, std::strcspn(line, "\n"));
    }
    std::vector<Game> games;
    for (const auto& name : names) games.push_back({name, false, true});
    std::vector<std::uint8_t> scratch(games.size());
    auto r = importCatalog(readFile, nullptr, games.data(), games.size(), scratch.data());
    std::printf("%s\t%zu\t%zu\n", message(r.error), r.line, r.matched);
    for (const auto& g : games) std::printf("%d%d", g.star, g.hidden);
    return 0;
}

struct Source {
    std::string_view bytes;
    int chunk;
    bool fail;
};

static int readChunk(void* source, char* data, int capacity) {
    auto& s = *static_cast<Source*>(source);
    if (s.bytes.empty()) return s.fail ? -1 : 0;
    auto n = std::min({capacity, s.chunk, static_cast<int>(s.bytes.size())});
    std::memcpy(data, s.bytes.data(), n);
    s.bytes.remove_prefix(n);
    return n;
}

#define CHECK(test) do { if (!(test)) { std::fprintf(stderr, "FAIL %d: %s\n", __LINE__, #test); return 1; } } while (false)
int main(int argc, char** argv) {
    if (argc == 2 && std::strcmp(argv[1], "--probe") == 0) return probe();
    constexpr auto catalog = "NyxDS-v1\tstar\thidden\r\nJuegos/Árbol.nds\t1\t0\r\n";
    for (int chunk = 1; chunk <= 64; ++chunk) {
        Game game{"Juegos/Árbol.nds", false, true};
        std::uint8_t scratch = 255;
        Source broken{catalog, chunk, true};
        auto r = importCatalog(readChunk, &broken, &game, 1, &scratch);
        CHECK(r.error == Error::read && r.line == 3 && !r.matched);
        CHECK(!game.star && game.hidden);
        Source good{catalog, chunk, false};
        r = importCatalog(readChunk, &good, &game, 1, &scratch);
        CHECK(r.error == Error::ok && r.matched == 1 && game.star && !game.hidden);
    }
    Source input{catalog, 1, false};
    Game bad[] = {{"Juegos/B.nds"}, {"Juegos/A.nds"}};
    std::uint8_t scratch[2];
    CHECK(importCatalog(readChunk, &input, bad, 2, scratch).error == Error::inventory);
    bad[1] = bad[0];
    CHECK(importCatalog(readChunk, &input, bad, 2, scratch).error == Error::inventory);
    CHECK(importCatalog(readChunk, &input, nullptr, 0, nullptr).error == Error::ok);
    std::puts("OK: 64 cortes, fallo de lectura e inventarios");
}
