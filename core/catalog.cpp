#include "catalog.hpp"
#include <algorithm>

namespace nyx {
using View = std::string_view;

const char* message(Error error) {
    switch (error) {
        case Error::ok: return "OK";
        case Error::inventory: return "Inventario inválido";
        case Error::read: return "Error de lectura";
        case Error::tooLong: return "Fila de más de 1024 bytes";
        case Error::encoding: return "UTF-8 inválido";
        case Error::header: return "Cabecera incorrecta";
        case Error::fields: return "Se esperan tres campos";
        case Error::path: return "Ruta inválida";
        case Error::flags: return "Se requiere 0 o 1";
    }
    return "Error desconocido";
}

static bool utf8(View s) {
    for (std::size_t i = 0; i < s.size();) {
        const auto lead = static_cast<unsigned char>(s[i++]);
        if (lead < 0x80) continue;
        if (lead < 0xc2 || lead > 0xf4) return false;
        int extra = lead < 0xe0 ? 1 : lead < 0xf0 ? 2 : 3;
        if (s.size() - i < static_cast<std::size_t>(extra)) return false;
        const auto second = static_cast<unsigned char>(s[i]);
        // Exclude overlong forms, surrogate code points and values above U+10FFFF.
        if ((lead == 0xe0 && second < 0xa0) || (lead == 0xed && second >= 0xa0) ||
            (lead == 0xf0 && second < 0x90) || (lead == 0xf4 && second >= 0x90)) return false;
        while (extra--) if ((s[i++] & 0xc0) != 0x80) return false;
    }
    return true;
}

static bool asciiEquals(View s, View lower) {
    if (s.size() != lower.size()) return false;
    for (std::size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c != lower[i]) return false;
    }
    return true;
}

bool validPath(View s) {
    if (s.size() < 12 || !asciiEquals(s.substr(0, 7), "juegos/") ||
        !asciiEquals(s.substr(s.size() - 4), ".nds") || !utf8(s)) return false;
    for (std::size_t i = 0; i < s.size(); ++i) {
        const auto c = static_cast<unsigned char>(s[i]);
        if (c < 32 || c == 127 || c == ':' || c == '\\') return false;
        if (c == 0xc2 && static_cast<unsigned char>(s[i+1]) < 0xa0) return false;
    }
    s.remove_prefix(7);
    for (;;) {
        auto slash = s.find('/');
        if (slash == View::npos) return s.size() > 4;
        auto dir = s.substr(0, slash);
        if (dir.empty() || dir == "." || dir == "..") return false;
        s.remove_prefix(slash + 1);
    }
}

Result importCatalog(Read read, void* source, Game* games, std::size_t count,
                     std::uint8_t* scratch) {
    if (count && (!games || !scratch)) return {Error::inventory, 0, 0};
    for (std::size_t i = 0; i < count; ++i) {
        if (!validPath(games[i].path) || (i && games[i-1].path >= games[i].path))
            return {Error::inventory, 0, 0};
        scratch[i] = 0;
    }

    bool header = false;
    auto parse = [&](View row) -> Error {
        if (row.empty()) return Error::ok;
        if (!utf8(row)) return Error::encoding;
        if (!header) {
            header = row == "NyxDS-v1\tstar\thidden";
            return header ? Error::ok : Error::header;
        }
        auto a = row.find('\t');
        if (a == View::npos) return Error::fields;
        auto b = row.find('\t', a+1);
        if (b == View::npos || row.find('\t', b+1) != View::npos) return Error::fields;
        auto path = row.substr(0, a);
        if (!validPath(path)) return Error::path;
        auto star = row.substr(a+1, b-a-1), hidden = row.substr(b+1);
        if ((star != "0" && star != "1") || (hidden != "0" && hidden != "1"))
            return Error::flags;
        if (count) {
            auto game = std::lower_bound(games, games + count, path,
                [](const Game& g, View key) { return g.path < key; });
            if (game != games + count && game->path == path)
                scratch[game - games] = 4 | (star == "1" ? 1 : 0) | (hidden == "1" ? 2 : 0);
        }
        return Error::ok;
    };

    char chunk[512], row[maxLine + 1]; // Allow CR before LF at the limit.
    std::size_t used = 0, line = 1;
    for (;;) {
        const int n = read(source, chunk, sizeof chunk);
        if (n < 0 || n > static_cast<int>(sizeof chunk)) return {Error::read, line, 0};
        if (!n) break;
        for (int i = 0; i < n; ++i) {
            const char c = chunk[i];
            if (c != '\n') {
                if (used > maxLine || (used == maxLine && c != '\r'))
                    return {Error::tooLong, line, 0};
                row[used++] = c;
                continue;
            }
            if (used && row[used-1] == '\r') --used;
            auto error = parse({row, used});
            if (error != Error::ok) return {error, line, 0};
            used = 0;
            ++line;
        }
    }
    if (used > maxLine) return {Error::tooLong, line, 0};
    auto error = parse({row, used});
    if (error != Error::ok) return {error, line, 0};
    if (!header) return {Error::header, 1, 0};

    std::size_t matched = 0;
    for (std::size_t i = 0; i < count; ++i) {
        if (!scratch[i]) continue;
        games[i].star = scratch[i] & 1;
        games[i].hidden = scratch[i] & 2;
        ++matched;
    }
    return {Error::ok, 0, matched};
}
} // namespace nyx
