#include "library.hpp"
#include "search.hpp"
#include <algorithm>

namespace nyx {
Library::Library(Game* games, int count, int* indices, const int* order, std::uint8_t* matches)
    : games(games), count(count), indices(indices), order(order), matches(matches) {
    rebuild();
}

const Game* Library::at(int index) const {
    return index >= 0 && index < visible ? &games[indices[index]] : nullptr;
}

void Library::select(int position) {
    auto& c = cursor();
    c.position = std::clamp(position, 0, std::max(0, visible - 1));
    c.first = std::clamp(c.first, std::max(0, c.position - rows + 1),
                         std::min(c.position, std::max(0, visible - rows)));
}

void Library::rebuild() {
    visible = 0;
    for (int i = 0; i < count; ++i) {
        const int j = order ? order[i] : i;
        const auto& game = games[j];
        if (game.hidden || (stars && !game.star)) continue;
        if (!term.empty() && !(matches ? matches[j] : matchesTitle(game.path, term))) continue;
        indices[visible++] = j;
    }
    select(position());
}

void Library::filter(std::string_view text) {
    if (card || filtering() || (text.empty() && term.empty())) return;
    for (int i = 0; i < 2; ++i) {
        if (term.empty()) unfiltered[i] = cursors[i];
        cursors[i] = text.empty() ? unfiltered[i] : Cursor{};
    }
    term = text;
    if (matches && !term.empty() && count) {
        scan = 0;
        if (count <= 16) advanceFilter();
    } else rebuild();
}

void Library::advanceFilter() {
    if (!filtering()) return;
    // Bound both the number of comparisons and the bytes in long filenames.
    int bytes = 2400;
    const int limit = std::min(count,scan+100);
    while (scan < limit && bytes > 0) {
        auto path = games[scan].path;
        matches[scan++] = matchesTitle(path,term);
        bytes -= static_cast<int>(path.size());
    }
    if (scan == count) {
        scan = -1;
        rebuild();
    }
}

bool Library::jump(char letter) {
    for (int i = 0; i < visible; ++i) {
        if (matchesTitle(at(i)->path, {&letter, 1}, true)) {
            select(i);
            return true;
        }
    }
    return false;
}

void Library::apply(Command command) {
    if (filtering()) return;
    const auto action = command.action;
    if (action == Action::back) {
        if (card) card = false;
        else if (!term.empty()) filter({});
        else if (stars) apply({Action::all});
    } else if (action == Action::toggleStar && visible) {
        auto& game = games[indices[position()]];
        game.star = !game.star;
        if (stars) {
            // A removed game must never leave its card pointing at a neighbour.
            card = false;
            rebuild();
        }
    } else if (!card) {
        switch (action) {
        case Action::all:
        case Action::favorites:
        case Action::switchList:
            stars = action == Action::switchList ? !stars : action == Action::favorites;
            rebuild();
            break;
        case Action::move:
            select(position() + command.amount);
            break;
        case Action::scroll: {
            const int next = std::clamp(first() + command.amount, 0, std::max(0, visible - rows));
            const int delta = next - first();
            cursor().first = next;
            select(position() + delta);
            break;
        }
        case Action::openRow:
            if (command.amount < 0 || command.amount >= rows || !at(first() + command.amount)) break;
            select(first() + command.amount);
            card = true;
            break;
        case Action::open:
            card = visible > 0;
            break;
        default: break;
        }
    }
}
} // namespace nyx
