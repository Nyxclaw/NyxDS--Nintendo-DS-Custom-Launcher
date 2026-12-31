#include "library.hpp"
#include <algorithm>

namespace nyx {
Library::Library(Game* games, int count, int* indices)
    : games(games), count(count), indices(indices) {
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
    for (int i = 0; i < count; ++i)
        if (!games[i].hidden && (!stars || games[i].star)) indices[visible++] = i;
    select(position());
}

void Library::apply(Command command) {
    const auto action = command.action;
    if (action == Action::back) {
        if (card) card = false;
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
