#include "bridge.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;
using namespace bridge;
#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"FAIL %d: %s\n",__LINE__,#x); std::exit(1); } } while (false)
namespace {
archive::Inventory data;
auto& a = data.games[0];
auto& b = data.games[1];
const fs::path file = "NyxDS/user/overrides.tsv";
const fs::path catalog = "NyxDS/catalog.tsv";
const std::string header = "NyxDS-v1\tstar\thidden\n";
const std::string first = header+"Juegos/A.nds\t1\t0\nJuegos/B.nds\t1\t1\nJuegos/Extra.nds\t1\t0\n";

void write(const fs::path& path, const std::string& bytes) {
    std::ofstream out(path,std::ios::binary);
    CHECK(out << bytes);
}
std::string read(const fs::path& path) {
    std::ifstream in(path,std::ios::binary);
    CHECK(in);
    return {std::istreambuf_iterator<char>(in),{}};
}
Store boot(int count = 2) {
    a = {"Juegos/A.nds"};
    b = {"Juegos/B.nds"};
    data.count = count;
    data.status = archive::Status::ready;
    Store store;
    store.load(data);
    return store;
}

void cycle() {
    auto store = boot();
    CHECK(!fs::exists("NyxDS") && !a.star);
    fs::create_directory("NyxDS");
    write(catalog,first);
    store = boot();
    CHECK(store.catalog().matched == 2 && a.star && b.star && b.hidden);
    a.star = false;
    CHECK(store.change(a,false));
    CHECK(read(catalog) == first);
    write(catalog,header+"Juegos/A.nds\t1\t1\nJuegos/B.nds\t0\t0\n");
    store = boot();
    CHECK(!a.star && a.hidden && !b.star && !b.hidden);
    CHECK(store.isLocal(a) && store.pcStar(a) && !store.isLocal(b));
    b.star = true;
    CHECK(store.change(b,false));
    store = boot(1);
    a.star = store.pcStar(a);
    CHECK(store.change(a,true));
    store = boot();
    CHECK(a.star && !store.isLocal(a) && b.star && store.isLocal(b));
    write(catalog,first+"Juegos/../bad.nds\t0\t0\n");
    store = boot();
    CHECK(store.catalog().line == 5 && !a.star && b.star && !b.hidden);
    write(file,"broken");
    store = boot();
    CHECK(store.warning() && store.isLocal(a) && !a.star && b.star);
    b.star = false;
    CHECK(store.change(b,false));
    store = boot();
    CHECK(!b.star && store.isLocal(b));
    write(file,"bad");
    write(file.string()+".bak","bad");
    store = boot();
    CHECK(!store.change(a,false) && store.warning() && read(file)=="bad");
}

void interrupt(Step step, bool existing) {
    auto store = boot();
    if (existing) {
        b.star = true;
        CHECK(store.change(b,false));
        CHECK(store.change(a,false)); // exercise replacement of a previous backup
    }
    a.star = true;
    CHECK(!store.change(a,false,step));
    store = boot();
    const bool complete = step != Step::prepared && step != Step::opened && step != Step::body;
    CHECK(a.star == (existing ? step == Step::promoted : complete));
    CHECK(b.star == existing);
    a.star = !a.star;
    const bool expected = a.star;
    CHECK(store.change(a,false));
    store = boot();
    CHECK(a.star == expected && b.star == existing);
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--card") {
        auto store = boot();
        CHECK(a.star && b.hidden);
        a.star = false;
        CHECK(store.change(a,false));
        return 0;
    }
    if (argc == 2 && std::string(argv[1]) == "--reboot") {
        auto store = boot();
        CHECK(!a.star && store.pcStar(a) && store.isLocal(a) && b.star && !b.hidden);
        return 0;
    }
    const auto cwd = fs::current_path();
    const auto root = fs::temp_directory_path()/("nyx-bridge-"+std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count()));
    CHECK(fs::create_directory(root));
    fs::current_path(root);
    cycle();
    int n = 0;
    for (auto step : {Step::prepared,Step::opened,Step::body,Step::closed,Step::verified,
                      Step::cleared,Step::rotated,Step::promoted}) {
        for (bool existing : {false,true}) {
            auto folder = root/std::to_string(++n);
            CHECK(fs::create_directory(folder));
            fs::current_path(folder);
            interrupt(step,existing);
        }
    }
    // Interrupt the recovery itself. Never truncate a sole valid temporary copy.
    for (bool existing : {false,true}) {
        auto folder = root/std::to_string(++n);
        CHECK(fs::create_directory(folder));
        fs::current_path(folder);
        auto interrupted = boot();
        if (existing) {
            b.star = true;
            CHECK(interrupted.change(b,false));
        }
        a.star = true;
        CHECK(!interrupted.change(a,false,Step::rotated));
        interrupted = boot();
        CHECK(interrupted.warning() && a.star != existing && b.star == existing);
        a.star = !a.star;
        CHECK(!interrupted.change(a,false,Step::prepared));
        interrupted = boot();
        CHECK(a.star != existing && b.star == existing);
    }
    fs::current_path(root);
    fs::create_directory("locked");
    fs::current_path("locked");
    write("NyxDS","unrelated");
    auto store = boot();
    a.star = true;
    CHECK(!store.change(a,false) && a.star && store.warning() && read("NyxDS")=="unrelated");
    fs::current_path(cwd);
    fs::remove_all(root);
    std::puts("PASS: catalog, local stars, reset, missing titles, recovery, read-only and interrupted recovery");
}
