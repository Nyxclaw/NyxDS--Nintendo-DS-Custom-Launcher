#include <nds.h>
#include "display.hpp"

int main() {
    using namespace foundation;
    videoSetMode(MODE_5_2D);
    videoSetModeSub(MODE_5_2D);
    lcdMainOnTop();
    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);
    const int top = bgInit(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0);
    const int bottom = bgInitSub(3, BgType_Bmp16, BgSize_B16_256x256, 0, 0);
    auto* upper = bgGetGfxPtr(top);
    auto* lower = bgGetGfxPtr(bottom);

    constexpr unsigned masks[] = {KEY_LEFT, KEY_UP, KEY_DOWN, KEY_RIGHT, KEY_L, KEY_R,
                                  KEY_A, KEY_B, KEY_X, KEY_Y, KEY_START, KEY_SELECT};
    static_assert(sizeof(masks) / sizeof(*masks) == buttons);
    State state;
    draw(upper, lower, state);
    while (pmMainLoop()) {
        swiWaitForVBlank();
        scanKeys();
        const unsigned raw = keysHeld();
        unsigned keys = 0;
        for (int i = 0; i < buttons; ++i)
            if (raw & masks[i]) keys |= 1u << i;
        touchPosition touch{};
        const bool contact = (raw & KEY_TOUCH) && touchRead(&touch);
        const State before = state;
        state.sample(keys, contact, touch.px, touch.py);
        draw(upper, lower, state, &before);
    }
    return 0;
}
