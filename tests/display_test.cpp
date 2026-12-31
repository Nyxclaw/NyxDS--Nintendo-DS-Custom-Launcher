#include "display.hpp"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>

using namespace foundation;
namespace {
using Frame = std::array<Pixel,width*height>;
Frame top, bottom, refTop, refBottom;
State current;

void check(bool ok, const char* reason) {
    if (!ok) {
        std::fprintf(stderr,"%s\n",reason);
        std::exit(1);
    }
}

void tick(unsigned keys, bool touch = false, int x = 0, int y = 0) {
    State old = current;
    current.sample(keys, touch, x, y);
    draw(top.data(), bottom.data(), current, &old);
    draw(refTop.data(), refBottom.data(), current);
    check(top == refTop && bottom == refBottom, "Incremental redraw left stale pixels");
}

// Two 256x192 screens in one portable RGB reference for the emulator test.
void save(const char* file) {
    auto* out = std::fopen(file, "wb");
    check(out != nullptr, "Cannot save frame");
    std::fprintf(out, "P6\n256 384\n255\n");
    for (const auto* frame : {&top, &bottom})
        for (Pixel p : *frame)
            for (int shift : {0,5,10}) std::fputc(((p >> shift) & 31)*255/31, out);
    check(!std::fclose(out), "Failed writing frame");
}
}

int main(int argc, char**) {
    draw(top.data(), bottom.data(), current);
    check(top != bottom, "Screens must differ");
    for (const auto* frame : {&top, &bottom})
        for (auto p : *frame) check(p & 0x8000, "Unexpected transparent pixel");
    if (argc > 1) save("idle.ppm");
    tick(0, true, -1, 0);
    tick(0, true, 256, 191);
    tick(0, true, 0, 192);
    check(!current.down && !current.hits && current.x == -1, "Out-of-range contact");
    for (int i = 0; i < buttons; ++i) {
        tick(1u << i);
        check(current.held == (1u << i), "Wrong held button");
        tick(0);
        check(!current.held && current.seen == (2u << i)-1, "Lost button history");
    }
    check(!current.done(), "Missing stylus test");
    for (int i = 0; i < targets; ++i) {
        tick(0, true, targetX[i]+15, targetY[i]);
        check(current.hits == (1u << i)-1, "False hit");
        tick(0, true, targetX[i], targetY[i]);
        check(current.hits == (2u << i)-1, "Target missed");
        tick(0);
        check(!current.down && current.x == targetX[i], "Release lost position");
    }
    check(current.done(), "Incomplete");
    if (argc > 1) save("complete.ppm");
    tick(0xffffu, true, 0, 0);
    tick(0, true, 255, 191);
    for (int y = 0; y < height; ++y) tick(0, true, y+4, y);
    tick(0);
    check(current.done(), "History lost after drag");
    std::puts("OK: 12 keys, 5 targets, clipping, drag, full and incremental frames");
}
