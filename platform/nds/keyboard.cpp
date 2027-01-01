#include "controls.hpp"
#include <cstring>
#include <cstdlib>

namespace eclipse {
bool Controls::browse(nyx::Library& library, Key key, bool contact, int x, int y) {
    usePC = false;
    if (editor.active) return edit(library,key,contact,x,y);
    archiveMode = true;
    const bool wasStats = measuring;
    auto command = sample(library,key,contact,x,y);
    if (openSearch) {
        openSearch = false;
        editor = {};
        editor.active = true;
        std::strcpy(editor.text,filterText);
        return true;
    }
    if (command.action == nyx::Action::none) return wasStats != measuring;
    library.apply(command);
    if (library.query().empty()) filterText[0] = 0;
    return true;
}

bool Controls::edit(nyx::Library& library, Key key, bool contact, int x, int y) {
    const bool press = key != held;
    held = key;
    if (key != Key::none) {
        touching = contact;
        cancelled = true;
        if (!press) return false;
    } else if (contact) {
        if (!touching) {
            touching = true;
            cancelled = false;
            startX = x;
            startY = y;
        }
        if (x < 0 || x >= 256 || y < 0 || y >= 192 ||
            std::abs(x-startX) > 6 || std::abs(y-startY) > 6) cancelled = true;
        return false;
    } else {
        if (!touching) return false;
        touching = false;
        if (cancelled || startY < 40) return false;
        if (startY < 140) {
            editor.selected = (startY-40)/25*9 + startX*9/256;
            key = Key::a;
        } else if (startY < footer) {
            if (startX < 80) key = Key::shoulder;
            else if (startX < 168) key = Key::start;
            else { editor.text[0] = 0; key = Key::y; }
        } else key = startX < 80 ? Key::b : startX < 168 ? Key::x : Key::y;
    }
    auto& pos = editor.selected;
    auto n = std::strlen(editor.text);
    editor.noInitial = false;
    switch (key) {
    case Key::left: pos = (pos+35)%36; break;
    case Key::right: pos = (pos+1)%36; break;
    case Key::up: pos = (pos+27)%36; break;
    case Key::down: pos = (pos+9)%36; break;
    case Key::a:
    case Key::shoulder:
        if (n < queryLimit) {
            editor.text[n] = key == Key::a ? alphabet[pos] : ' ';
            editor.text[n+1] = 0;
        }
        break;
    case Key::x: if (n) editor.text[n-1] = 0; break;
    case Key::b: editor.active = false; break;
    case Key::start:
        editor.noInitial = !library.jump(alphabet[pos]);
        editor.active = editor.noInitial;
        break;
    case Key::y:
        std::strcpy(filterText,editor.text);
        library.filter(filterText);
        editor.active = false;
        break;
    default: return false;
    }
    return true;
}
} // namespace eclipse
