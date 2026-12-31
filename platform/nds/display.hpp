#pragma once
#include <cstdint>

namespace foundation {
using Pixel = std::uint16_t;
constexpr int width = 256, height = 192;
constexpr int buttons = 12, targets = 5;
constexpr int targetX[] = {32, 224, 128, 32, 224};
constexpr int targetY[] = {51, 51, 96, 141, 141};

struct State {
    unsigned held = 0, seen = 0, hits = 0;
    int x = -1, y = -1;
    bool down = false;

    void sample(unsigned keys, bool contact, int px, int py);
    bool done() const { return seen == 0xfff && hits == 31; }
};

// Volatile halfword writes also work directly on the two DS bitmap backgrounds.
void draw(Pixel* top, Pixel* bottom, const State& now, const State* before = nullptr);
}
