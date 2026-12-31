#include "demo.hpp"
#include "eclipse.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace eclipse;
using namespace nyx;

namespace {
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr,"FAIL %d: %s\n",__LINE__,#expr); std::exit(1); } } while (false)

using Frame = std::array<Pixel, width*height>;
Frame top, bottom, refTop, refBottom;
constexpr int count = std::size(sample);
Game games[count];
int indices[count];
Controls controls;
const Metrics metrics{1234567,89000000,1234,0};
bool saveFrames = false;

void save(const char* path) {
    if (!saveFrames) return;
    auto* out = std::fopen(path, "wb");
    CHECK(out);
    std::fprintf(out, "P6\n256 384\n255\n");
    for (const auto* frame : {&top,&bottom})
        for (Pixel p : *frame)
            for (int shift : {0,5,10}) std::fputc(((p >> shift) & 31)*255/31, out);
    CHECK(!std::fclose(out));
}

void exercise() {
    std::copy_n(sample,count,games);
    Library lib(games,count,indices);
    int minutes = 12*60+34;
    View view = snapshot(lib,minutes,false);
    draw(top.data(),bottom.data(),view,metrics);
    save("eclipse.ppm");
    auto tick = [&](Key key = Key::none, bool contact = false, int x = 0, int y = 0) {
        lib.apply(controls.sample(lib,key,contact,x,y));
        auto next = snapshot(lib,minutes,controls.stats());
        draw(top.data(),bottom.data(),next,metrics,&view);
        view = next;
        draw(refTop.data(),refBottom.data(),view,metrics);
        CHECK(top == refTop && bottom == refBottom);
        for (auto* frame : {&top,&bottom}) for (auto p : *frame) CHECK(p & 0x8000);
    };
    auto press = [&](Key key) { tick(key); tick(); };
    auto touch = [&](int x, int y) { tick(Key::none,true,x,y); };
    auto tap = [&](int x, int y) { touch(x,y); tick(); };

    CHECK(view.count == 12 && view.focus().star);
    press(Key::right);
    CHECK(view.position == 5 && view.first == 1);
    save("page.ppm");
    press(Key::shoulder);
    CHECK(view.favorites && view.count == 1);
    save("favorite.ppm");
    press(Key::a);
    CHECK(view.card);
    save("starcard.ppm");
    press(Key::x);
    CHECK(!view.card && !view.count && !lib.at(0));
    save("empty.ppm");
    press(Key::a); press(Key::x); press(Key::down);
    CHECK(!view.card && !view.count);
    press(Key::b);
    CHECK(!view.favorites && view.position == 5 && view.first == 1);
    press(Key::down);
    CHECK(view.position == 6 && view.first == 2);
    save("other.ppm");
    press(Key::a);
    CHECK(view.card && view.focus().path == sample[6].path);
    save("card.ppm");
    press(Key::b);
    CHECK(!view.card && view.position == 6 && view.first == 2);
    touch(70,145); touch(70,85); tick();
    CHECK(!view.card && view.first == 4 && view.position == 8);
    save("drag.ppm");
    tap(80,66);
    CHECK(view.card && view.position == 5);
    save("tapped.ppm");
    tap(186,178);
    CHECK(view.card && view.focus().star);
    save("marked.ppm");
    tap(51,178);
    CHECK(!view.card && view.position == 5 && view.first == 4);
    save("returned.ppm");
    tap(130,12);
    CHECK(view.favorites && view.focus().path == sample[5].path);
    save("newstar.ppm");
    tap(186,178);
    CHECK(view.favorites && !view.count);
    tap(131,120);
    CHECK(!view.favorites && view.position == 5 && view.first == 4);
    save("all.ppm");
    press(Key::start);
    CHECK(view.stats);
    save("stats.ppm");
    press(Key::b);
    CHECK(!view.stats);
    tap(221,12);
    tap(44,182);
    CHECK(!view.stats);
    touch(70,62); touch(81,62); touch(70,62); tick();
    touch(70,62); touch(70,70); tick();
    tap(256,170); tap(-1,29); tap(30,192);
    CHECK(!view.card && view.position == 5);
    for (int i = 0; i < 40; ++i) tick(Key::x);
    tick();
    CHECK(view.focus().star);
    touch(70,62); tick(Key::up,true,70,62); tick();
    CHECK(!view.card && view.position == 4);
    for (int i = 0; i < 26; ++i) tick(Key::down);
    tick();
    CHECK(view.position == 7);
    ++minutes;
    tick();
    for (int i = 0; i < count; ++i) press(Key::down);
    CHECK(view.position == count-1 && view.first == count-rows);
    for (int i = 0; i < count; ++i) press(Key::up);
    CHECK(view.position == 0 && view.first == 0);
}

void inventory(int n) {
    std::vector<Game> entries(n);
    std::vector<int> index(n);
    for (int i = 0; i < n; ++i) entries[i] = sample[i%count];
    Library lib(entries.data(),n,index.data());
    lib.apply({Action::move,n});
    CHECK(lib.position() == n-1 && lib.at(n-1) == &entries.back());
    lib.apply({Action::openRow,rows});
    CHECK(!lib.details());
    const auto start = std::chrono::steady_clock::now();
    constexpr int frames = 600;
    auto old = snapshot(lib,0,false);
    draw(top.data(),bottom.data(),old,metrics);
    for (int i = 0; i < frames; ++i) {
        lib.apply({Action::move,(i/10)%2 ? 1 : -1});
        auto next = snapshot(lib,0,false);
        draw(top.data(),bottom.data(),next,metrics,&old);
        old = next;
    }
    const auto us = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now()-start).count();
    std::printf("Host: n=%d, %d frames, %.2f us/frame, inventory + index %zu bytes\n",
                n, frames, double(us)/frames, n*(sizeof(Game)+sizeof(int)));
}
} // namespace

int main(int argc, char**) {
    saveFrames = argc > 1;
    exercise();
    Game items[] = {{"A",true,true},{"B",true},{"C",true},{"D",false}};
    int map[4];
    Library lib(items,4,map);
    CHECK(lib.size() == 3 && !lib.at(-1) && !lib.at(3));
    lib.apply({Action::favorites});
    CHECK(lib.size() == 2 && lib.at(0) == &items[1]);
    lib.apply({Action::openRow,2});
    CHECK(!lib.details());
    lib.apply({Action::move,1});
    lib.apply({Action::toggleStar});
    CHECK(lib.size() == 1 && lib.position() == 0 && lib.at(0) == &items[1]);
    CHECK(!items[2].star && items[0].star);
    Metrics measured;
    measured.record(16666,false);
    measured.record(16667,true);
    CHECK(measured.frames == 2 && measured.updates == 1 && measured.peakUs == 16667 && measured.overBudget == 1);
    for (int n : {1,100,1000}) inventory(n);
    std::puts("OK: keys, taps, drag, empty favorites, card return, incremental frames");
}
