#include <nds.h>
#include <algorithm>
#include <array>
#include <ctime>
#include <iterator>
#ifdef NYX_ARCHIVE
#include "archive.hpp"
#include <fat.h>
#ifdef NYX_BRIDGE
#include "bridge_browser.hpp"
#endif
#else
#include "demo.hpp"
#endif
#include "eclipse.hpp"

namespace {
using eclipse::Key;
Key button(unsigned keys) {
    if (keys & KEY_B) return Key::b;
    if (keys & KEY_START) return Key::start;
    if (keys & KEY_Y) return Key::y;
    if (keys & KEY_X) return Key::x;
    if (keys & KEY_A) return Key::a;
    if (keys & (KEY_L | KEY_R)) return Key::shoulder;
    if (keys & KEY_UP) return Key::up;
    if (keys & KEY_DOWN) return Key::down;
    if (keys & KEY_LEFT) return Key::left;
    if (keys & KEY_RIGHT) return Key::right;
    return Key::none;
}

int clockMinutes() {
    const auto now = std::time(nullptr);
    const auto* local = std::localtime(&now);
    return local ? local->tm_hour * 60 + local->tm_min : -1;
}
}

int main() {
    using namespace eclipse;
    videoSetMode(MODE_5_2D);
    videoSetModeSub(MODE_5_2D);
    lcdMainOnTop();
    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);
    auto* top = bgGetGfxPtr(bgInit(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0));
    auto* bottom = bgGetGfxPtr(bgInitSub(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0));

    Metrics metrics;
    // Calico only starts its monotonic timer automatically for scheduled tasks.
    tickInit();
#ifdef NYX_ARCHIVE
    static archive::Inventory data;
    constexpr const char* root = "fat:/";
    auto loading = archive::Browser(data,root).view(clockMinutes());
#ifdef NYX_BRIDGE
    loading.bridge = "BRIDGE 0.6";
#endif
    draw(top,bottom,loading,metrics);
    if (fatInitDefault()) {
        archive::Scan scan(data,root);
        while (scan.batch()) {
            if (!pmMainLoop()) return 0;
            swiWaitForVBlank();
        }
    } else data.status = archive::Status::noCard;
#ifdef NYX_BRIDGE
    static bridge::Store store;
    store.load(data);
    bridge::Browser browser(data,root,store);
#else
    archive::Browser browser(data,root);
#endif
    auto view = browser.view(clockMinutes());
#else
    constexpr int count = std::size(sample);
    std::array<nyx::Game, count> games;
    std::copy_n(sample, count, games.begin());
    int indices[count];
    nyx::Library library(games.data(), count, indices);
    Controls controls;
    auto view = snapshot(library, clockMinutes(), false);
#endif
    draw(top, bottom, view, metrics);
    int clockDelay = 60;
    while (pmMainLoop()) {
        swiWaitForVBlank();
        const auto start = tickGetCount();
        scanKeys();
        const unsigned keys = keysHeld();
        touchPosition touch{};
        const bool down = (keys & KEY_TOUCH) && touchRead(&touch);
        int minutes = view.minutes;
        if (--clockDelay == 0) {
            clockDelay = 60;
            minutes = clockMinutes();
        }
#ifdef NYX_ARCHIVE
        const bool changed = browser.update(button(keys),down,touch.px,touch.py);
        if (changed || view.minutes != minutes) {
            const auto next = browser.view(minutes);
#else
        const auto command = controls.sample(library, button(keys), down, touch.px, touch.py);
        const bool changed = command.action != nyx::Action::none || controls.stats() != view.stats;
        if (changed || view.minutes != minutes) {
            library.apply(command);
            const auto next = snapshot(library, minutes, controls.stats());
#endif
            draw(top, bottom, next, metrics, &view);
            view = next;
        }
        if (!view.stats) {
            const auto elapsed = tickGetCount() - start;
            metrics.record(static_cast<unsigned>(elapsed * 1000000 / TICK_FREQ), changed);
        }
    }
    return 0;
}
