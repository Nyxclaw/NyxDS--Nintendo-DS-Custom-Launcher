#include "search.hpp"

namespace nyx {
using Text = std::string_view;

Text basenameOf(Text path) {
    path.remove_prefix(path.rfind('/') + 1);
    return path.substr(0, path.rfind('.'));
}

namespace {
// Fold the Spanish alphabet without changing the stored path.
unsigned next(Text& s) {
    unsigned c = static_cast<unsigned char>(s.front());
    s.remove_prefix(1);
    if (c < 128) return c >= 'A' && c <= 'Z' ? c + 32 : c;
    if (c == 0xc3 && !s.empty()) {
        c = static_cast<unsigned char>(s.front()) | 32;
        s.remove_prefix(1);
        switch (c) {
        case 0xa1: return 'a';
        case 0xa9: return 'e';
        case 0xad: return 'i';
        case 0xb3: return 'o';
        case 0xba: case 0xbc: return 'u';
        case 0xb1: return 'n';
        default: return 256 + c;
        }
    }
    while (!s.empty() && (s.front() & 0xc0) == 0x80) {
        c = (c << 8) | static_cast<unsigned char>(s.front());
        s.remove_prefix(1);
    }
    return c;
}

bool digit(char c) { return c >= '0' && c <= '9'; }
Text number(Text& s) {
    auto start = s;
    while (!s.empty() && digit(s.front())) s.remove_prefix(1);
    auto digits = start.substr(0, start.size()-s.size());
    while (!digits.empty() && digits.front() == '0') digits.remove_prefix(1);
    return digits;
}
}

bool titleLess(const Game& a, const Game& b) {
    auto l = basenameOf(a.path), r = basenameOf(b.path);
    while (!l.empty() && !r.empty()) {
        if (digit(l.front()) && digit(r.front())) {
            auto x = number(l), y = number(r);
            if (x.size() != y.size()) return x.size() < y.size();
            if (x != y) return x < y;
        } else {
            auto x = next(l), y = next(r);
            if (x != y) return x < y;
        }
    }
    if (l.empty() != r.empty()) return l.empty();
    return a.path < b.path;
}

bool matchesTitle(Text path, Text query, bool prefix) {
    if (query.empty()) return true;
    auto s = basenameOf(path);
    while (!s.empty()) {
        auto name = s, q = query;
        while (!name.empty() && !q.empty()) {
            if (next(name) != next(q)) break;
            if (q.empty()) return true;
        }
        if (prefix) break;
        next(s);
    }
    return false;
}
} // namespace nyx
