#include "controls.hpp"
#include <cstdlib>
#include <cstring>

namespace eclipse {
using namespace nyx;

Command Controls::sample(const Library& library, Key key, bool contact, int x, int y) {
    const bool press = key != held;
    held = key;
    if (key != Key::none) {
        // Do not let a release act on a different view after a button press.
        touching = contact;
        cancelled = true;
        if (press) {
            delay = 20;
            if (key == Key::start || (measuring && key == Key::b)) {
                measuring = !measuring;
                return {};
            }
        } else if (--delay > 0) return {};
        else delay = 5;
        if (measuring) return {};
        switch (key) {
        case Key::up: return {Action::move, -1};
        case Key::down: return {Action::move, 1};
        case Key::left: return {Action::move, -rows};
        case Key::right: return {Action::move, rows};
        default: break;
        }
        if (!press) return {};
        switch (key) {
        case Key::y:
            usePC = archiveMode && library.details();
            openSearch = archiveMode && !library.details();
            return {};
        case Key::shoulder: return {Action::switchList};
        case Key::a: return {Action::open};
        case Key::b: return {Action::back};
        case Key::x: return {Action::toggleStar};
        default: return {};
        }
    }
    if (contact) {
        if (!touching) {
            touching = true;
            cancelled = dragged = false;
            startX = x;
            startY = anchor = y;
        }
        if (x < 0 || y < 0 || x >= 256 || y >= 192) cancelled = true;
        if (cancelled) return {};
        if (std::abs(x - startX) > 6 || std::abs(y - startY) > 6) dragged = true;
        if (dragged && !measuring && !library.details() && startY >= bar && startY < footer) {
            const int lines = (anchor - y) / rowHeight;
            if (lines) {
                anchor -= lines * rowHeight;
                return {Action::scroll, lines};
            }
        }
        return {};
    }
    if (!touching) return {};
    touching = false;
    if (dragged || cancelled) return {};
    if (measuring) {
        if (startY >= footer) measuring = false;
    } else if (startY >= footer) {
        if (!library.size()) return {library.query().empty() ? Action::all : Action::back};
        if (startX >= split) return {Action::toggleStar};
        return {library.details() ? Action::back : Action::open};
    } else if (archiveMode && library.details() && startY >= 124) {
        usePC = true;
    } else if (!library.details()) {
        if (startY < bar) {
            if (startX >= (archiveMode ? infoX : statsX)) measuring = true;
            else if (archiveMode && startX >= searchX) openSearch = true;
            else return {startX < (archiveMode ? 66 : tabWidth) ? Action::all : Action::favorites};
        } else if (!library.size()) {
            if (startY >= 108 && startY < 140 && startX >= 48 && startX < 208)
                return {library.query().empty() ? Action::all : Action::back};
        } else return {Action::openRow, (startY - bar) / rowHeight};
    }
    return {};
}
} // namespace eclipse
