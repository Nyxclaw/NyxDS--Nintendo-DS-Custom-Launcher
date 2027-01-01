#include "bridge_browser.hpp"
#include <array>
#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;
using namespace eclipse;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x); std::exit(1); } } while (false)
namespace {
archive::Inventory data;
using Surface = std::array<Pixel,width*height>;
Surface top, bottom, refTop, refBottom;
void save(const char* name) {
    std::ofstream f(fs::path("..")/(std::string(name)+".ppm"),std::ios::binary);
    f << "P6\n256 384\n255\n";
    for (auto* s : {&top,&bottom}) for (auto p : *s)
        for (int shift : {0,5,10}) f.put(static_cast<char>(((p>>shift)&31)*255/31));
    CHECK(f);
}
void scan() {
    archive::Scan scan(data,"./");
    while (scan.batch()) {}
    CHECK(data.count == 3);
}
}

int main() {
    CHECK(fs::create_directory("bridge-test"));
    fs::current_path("bridge-test");
    fs::create_directories("Juegos/Sub");
    fs::create_directory("NyxDS");
    for (auto name : {"A.nds","B.nds","Sub/C.nds","A.nds.sav"})
        std::ofstream(fs::path("Juegos")/name) << "synthetic";
    const char* base = "NyxDS-v1\tstar\thidden\nJuegos/A.nds\t1\t0\nJuegos/B.nds\t0\t1\n";
    std::ofstream("NyxDS/catalog.tsv") << base;
    fs::copy(".","../bridge-card",fs::copy_options::recursive);
    scan();
    bridge::Store store;
    store.load(data);
    bridge::Browser app(data,"./",store);
    auto view = app.view(754);
    CHECK(view.count == 2 && view.focus().star && !view.local);
    draw(top.data(),bottom.data(),view,{});
    save("bridge");
    auto tick = [&](Key k = Key::none, bool touch = false) {
        app.update(k,touch,80,140);
        auto next = app.view(754);
        draw(top.data(),bottom.data(),next,{},&view);
        view = next;
        draw(refTop.data(),refBottom.data(),view,{});
        CHECK(top == refTop && bottom == refBottom && !view.warning);
    };
    auto press = [&](Key k) { tick(k); tick(); };
    press(Key::x);
    CHECK(!view.focus().star && view.local);
    save("b-local");
    // Reopening the same disk clears the confirmation but retains the DS flag.
    auto resumed = view;
    resumed.bridge = "CATÁLOGO PC";
    draw(top.data(),bottom.data(),resumed,{});
    save("b-resume");
    draw(top.data(),bottom.data(),view,{});
    press(Key::a);
    CHECK(view.card && view.pcStar);
    save("b-detail");
    tick(Key::none,true); tick();
    CHECK(!view.local && view.focus().star);
    save("b-pc");
    press(Key::b);
    press(Key::shoulder);
    press(Key::x);
    CHECK(!view.count && view.favorites);
    press(Key::b);
    CHECK(view.count == 2 && !view.focus().star);
    std::ofstream("NyxDS/catalog.tsv") << base << "Juegos/Sub/C.nds\t1\t0\n";
    fs::copy(".","../bridge-reboot",fs::copy_options::recursive);
    scan();
    bridge::Store restarted;
    restarted.load(data);
    bridge::Browser second(data,"./",restarted);
    view = second.view(754);
    CHECK(view.local && !view.focus().star && view.items[1].star);
    draw(top.data(),bottom.data(),view,{});
    save("b-reboot");
    second.update(Key::a,false,0,0);
    second.update(Key::y,false,0,0);
    CHECK(second.view(754).focus().star && !second.view(754).local);
    std::puts("PASS: Bridge, touch, button, favorites, re-export and reboot");
}
