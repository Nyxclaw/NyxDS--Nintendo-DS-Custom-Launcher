#pragma once
#include "library.hpp"

namespace eclipse {
constexpr int bar = 24, rowHeight = 28, footer = bar + nyx::rows * rowHeight;
constexpr int tabWidth = 82, statsX = 186, split = 116;
enum class Key { none, up, down, left, right, shoulder, a, b, x, start };

class Controls {
public:
    nyx::Command sample(const nyx::Library& library, Key key, bool contact, int x, int y);
    bool stats() const { return measuring; }

private:
    Key held = Key::none;
    int delay = 0;
    bool touching = false, cancelled = false, dragged = false, measuring = false;
    int startX = 0, startY = 0, anchor = 0;
};
} // namespace eclipse
