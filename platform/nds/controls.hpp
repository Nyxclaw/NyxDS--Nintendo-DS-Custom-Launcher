#pragma once
#include "library.hpp"

namespace eclipse {
constexpr int bar = 24, rowHeight = 28, footer = bar + nyx::rows * rowHeight;
constexpr int tabWidth = 82, statsX = 186, split = 116;
enum class Key { none, up, down, left, right, shoulder, a, b, x, y, start };

constexpr char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
constexpr int searchX = 158, infoX = 226, queryLimit = 24;
struct Editor {
    char text[queryLimit+1]{};
    int selected = 0;
    bool active = false, noInitial = false, busy = false;
};

class Controls {
public:
    nyx::Command sample(const nyx::Library& library, Key key, bool contact, int x, int y);
    // Archive uses the same list gestures as Eclipse plus a search overlay.
    bool browse(nyx::Library& library, Key key, bool contact, int x, int y);
    Editor editor;
    bool usePC = false;
    bool stats() const { return measuring; }

private:
    bool archiveMode = false, openSearch = false;
    char filterText[queryLimit+1]{};
    bool edit(nyx::Library& library, Key key, bool contact, int x, int y);
    Key held = Key::none;
    int delay = 0;
    bool touching = false, cancelled = false, dragged = false, measuring = false;
    int startX = 0, startY = 0, anchor = 0;
};
} // namespace eclipse
