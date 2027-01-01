#include "archive.hpp"
#include "search.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <sys/resource.h>
#include <unistd.h>

using namespace archive;
using namespace eclipse;
namespace fs = std::filesystem;
namespace {
#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr,"FAIL %d: %s\n",__LINE__,#expr); std::exit(1); } } while (false)
Inventory data;
using Screen = std::array<Pixel,width*height>;
Screen top, bottom, refTop, refBottom;
bool frames;
char temp[] = "nyx-test-XXXXXX";
std::string root;

void save(const char* name) {
    if (!frames) return;
    auto* f = std::fopen(name,"wb");
    CHECK(f);
    std::fprintf(f,"P6\n256 384\n255\n");
    for (auto* s : {&top,&bottom}) for (auto p : *s)
        for (int shift : {0,5,10}) std::fputc(((p>>shift)&31)*255/31,f);
    CHECK(!std::fclose(f));
}

void scan(Status expected, int count) {
    Scan scanner(data,root.c_str());
    int batches = 0;
    while (scanner.batch(4)) ++batches;
    CHECK(data.status == expected && data.count == count);
    CHECK(batches >= count/4);
    for (int i = 1; i < count; ++i) CHECK(data.games[i-1].path < data.games[i].path);
}

void create(const fs::path& path) {
    std::ofstream f(path);
    CHECK(f << "synthetic");
}

void exercise() {
    auto dir = fs::path(root)/"Juegos";
    scan(Status::noFolder,0);
    fs::create_directories(dir/"Coleccion");
    scan(Status::ready,0);
    CHECK(Browser(data,root.c_str()).view(0).emptyMessage);
    auto nested = dir;
    for (int i=0; i<depthLimit; ++i) nested /= "deep";
    fs::create_directories(nested);
    create(nested/"Beyond.nds");
    scan(Status::incomplete,0);
    fs::remove_all(dir/"deep");
    create(dir/"Partida.nds.sav");
    create(dir/".nds");
    create(fs::path(root)/"Fuera.nds");
    for (auto name : {"Astro polar.nds","Brújula azul.nds","Luna 10.nds","Luna 2.nds",
                      "Sol naciente.nds","Torre de cristal.nds","Viento del sur.nds"})
        create(dir/name);
    create(dir/"Coleccion"/"Luna 2.nds");
    if (frames) {
        CHECK(!fs::exists("archive-card"));
        fs::copy(root,"archive-card",fs::copy_options::recursive);
    }
    fs::create_symlink("../Fuera.nds",dir/"Link.nds");
    fs::create_directory_symlink("..",dir/"Loop");
    scan(Status::ready,8);
    CHECK(data.games[data.order[2]].path == "Juegos/Coleccion/Luna 2.nds");
    CHECK(data.games[data.order[4]].path == "Juegos/Luna 10.nds");
    Browser browser(data,root.c_str());
    auto view = browser.view(754);
    draw(top.data(),bottom.data(),view,{});
    save("archive.ppm");
    auto tick = [&](Key key = Key::none, bool down = false, int x = 0, int y = 0) {
        browser.update(key,down,x,y);
        const auto next = browser.view(754);
        draw(top.data(),bottom.data(),next,{},&view);
        view = next;
        draw(refTop.data(),refBottom.data(),view,{});
        CHECK(top == refTop && bottom == refBottom);
    };
    auto press = [&](Key k) { tick(k); tick(); };
    auto tap = [&](int x, int y) { tick(Key::none,true,x,y); tick(); };
    press(Key::right);
    CHECK(view.position == 5 && view.first == 1);
    save("a-page.ppm");
    if (frames) {
        auto stats = view;
        stats.stats = true;
        draw(top.data(),bottom.data(),stats,{});
        save("a-stats.ppm");
        draw(top.data(),bottom.data(),view,{});
    }
    press(Key::y);
    CHECK(view.editor.active);
    save("a-keys.ppm");
    press(Key::right); press(Key::a); // B
    tap(241,77); // R
    tap(70,101); // U
    CHECK(std::string_view(view.editor.text) == "BRU");
    save("a-input.ppm");
    press(Key::y);
    CHECK(view.count == 1 && view.focus().path == "Juegos/Brújula azul.nds");
    save("a-filter.ppm");
    tap(80,37);
    CHECK(view.card && !view.missing);
    save("a-card.ppm");
    press(Key::b);
    CHECK(view.count == 1 && !view.card);
    press(Key::b);
    CHECK(view.position == 5 && view.first == 1 && view.count == 8);
    tap(190,12);
    tap(213,102); tap(213,102); // ZZ
    tap(210,180);
    CHECK(!view.count && !view.editor.active);
    save("a-none.ppm");
    tap(128,120);
    CHECK(view.position == 5 && view.first == 1);
    press(Key::y); press(Key::start);
    CHECK(!view.editor.active && view.position == 0);
    fs::remove(dir/"Astro polar.nds");
    press(Key::a);
    CHECK(view.card && view.missing);
    save("a-missing.ppm");
    press(Key::b);
    CHECK(!view.card && !view.missing);
    press(Key::down); press(Key::x); press(Key::shoulder);
    CHECK(view.count == 1 && view.focus().star);
    press(Key::x); press(Key::b);
    CHECK(view.position == 1 && view.count == 8);
    CHECK(fs::file_size(dir/"Partida.nds.sav") == 9);
    const auto longFile = "A" + std::string(170,'b') + "ú fin.nds";
    create(dir/longFile);
    scan(Status::ready,8);
    Browser longTitle(data,root.c_str());
    longTitle.update(Key::a,false,0,0);
    auto detail = longTitle.view(0);
    CHECK(detail.card && !detail.missing && detail.focus().path == "Juegos/"+longFile);
    draw(top.data(),bottom.data(),detail,{});
    save("a-long.ppm");
}

void scale(int n) {
    const auto dir = fs::path(root)/"jUEGOS";
    fs::create_directory(dir);
    for (int i=0; i<n; ++i) create(dir/("Ensayo "+std::to_string(i)+".NdS"));
    scan(Status::ready,n);
    Browser app(data,root.c_str());
    auto view = app.view(754);
    draw(top.data(),bottom.data(),view,{});
    if (frames) {
        const std::string label = "scale-"+std::to_string(n);
        fs::copy(root,label,fs::copy_options::recursive);
        save((label+".ppm").c_str());
        Browser search(data,root.c_str());
        auto tap = [&](int x,int y) {
            search.update(Key::none,true,x,y);
            search.update(Key::none,false,0,0);
        };
        tap(190,12);
        for (char digit : std::to_string(n-1)) tap(241,digit == '9' ? 127 : 102);
        tap(210,180);
        CHECK(search.filtering() == (n > 16));
        int batches = 0;
        while (search.filtering()) {
            CHECK(++batches < 30);
            search.update(Key::none,false,0,0);
        }
        auto result = search.view(754);
        CHECK(result.count == 1 && result.focus().path == data.games[data.order[n-1]].path);
        draw(top.data(),bottom.data(),result,{});
        save((label+"-found.ppm").c_str());
        result.stats = true;
        draw(top.data(),bottom.data(),result,{});
        save((label+"-stats.ppm").c_str());
        auto press = [&](Key key) {
            search.update(key,false,0,0);
            search.update(Key::none,false,0,0);
        };
        press(Key::x); press(Key::shoulder);
        CHECK(search.view(754).count == 1 && search.view(754).favorites);
        press(Key::x); press(Key::b); press(Key::b);
        CHECK(search.view(754).count == n && search.view(754).position == 0);
        draw(top.data(),bottom.data(),view,{});
    }
    const auto start = std::chrono::steady_clock::now();
    Key direction = Key::right;
    for (int i=0; i<600; ++i) {
        if (view.position == n-1) direction = Key::left;
        if (view.position == 0) direction = Key::right;
        app.update(direction,false,0,0);
        app.update(Key::none,false,0,0);
        auto next = app.view(754);
        draw(top.data(),bottom.data(),next,{},&view);
        view = next;
    }
    const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now()-start).count();
    CHECK(view.count == n);
    if (n == capacity) CHECK(view.position == 999);
    struct rusage usage{};
    CHECK(getrusage(RUSAGE_SELF,&usage) == 0);
    std::printf("Archive n=%d, 600 frames %.2f us/frame, paths %d B, inventory %zu B, maxrss %ld\n",
                n,double(elapsed)/600,data.used,sizeof(data),usage.ru_maxrss);
    if (n == capacity) {
        save("a-1000.ppm");
        create(dir/"Extra.nds");
        scan(Status::incomplete,capacity);
    }
}
}

int main(int argc, char**) {
    CHECK(mkdtemp(temp));
    root = std::string(temp)+"/";
    frames = argc > 1;
    CHECK(nyx::matchesTitle("Juegos/ÁÉÍÓÚÑü.nds","aeiounu"));
    CHECK(!nyx::matchesTitle("Juegos/RPG/A.nds","rpg"));
    CHECK(!nyx::matchesTitle("Juegos/Sol.nds","sop"));
    CHECK(nyx::matchesTitle("Juegos/ABC.nds","bc"));
    exercise();
    fs::remove_all(root+"Juegos");
    for (int n : {1,100,1000}) scale(n);
    fs::remove_all(temp);
    scan(Status::noCard,0);
    std::puts("OK: read-only inventory, search, keyboard, empty, return and unavailable file");
}
