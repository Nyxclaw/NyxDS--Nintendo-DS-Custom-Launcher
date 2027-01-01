#pragma once
#include "controls.hpp"

namespace eclipse {
using Pixel = std::uint16_t;
constexpr int width = 256, height = 192;

struct Metrics {
    unsigned frames = 0, updates = 0, peakUs = 0, overBudget = 0;
    void record(unsigned usec, bool changed);
};

// Copy flags, not pointers into a mutable inventory, for incremental drawing.
struct Row {
    std::string_view path;
    bool star = false;
};
struct View {
    Row items[nyx::rows];
    int first, position, count, minutes;
    bool favorites, card, stats;
    bool archive = false, missing = false, partial = false;
    const char* emptyMessage = nullptr;
    Editor editor{};
    char filter[queryLimit+1]{};
    const char* bridge = nullptr;
    const char* warning = nullptr;
    bool local = false, pcStar = false;
    const Row& focus() const { return items[position - first]; }
};
View snapshot(const nyx::Library& library, int minutes, bool stats);
void draw(Pixel* top, Pixel* bottom, const View& view, const Metrics& metrics,
          const View* previous = nullptr);
} // namespace eclipse
