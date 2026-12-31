#pragma once
#include "catalog.hpp"

namespace nyx {
constexpr int rows = 5;
enum class Action { none, move, scroll, openRow, open, back, toggleStar, all, favorites, switchList };

struct Command {
    Action action = Action::none;
    int amount = 0;
};

// The caller owns the games (in display order) and one index per game.
// Positions are relative to the active collection, never to the inventory.
class Library {
public:
    Library(Game* games, int count, int* indices);
    void apply(Command command);
    int size() const { return visible; }
    int position() const { return cursor().position; }
    int first() const { return cursor().first; }
    bool favorites() const { return stars; }
    bool details() const { return card; }
    const Game* at(int index) const;

private:
    struct Cursor { int position = 0, first = 0; };
    Cursor cursors[2];
    Cursor& cursor() { return cursors[stars]; }
    const Cursor& cursor() const { return cursors[stars]; }
    void rebuild();
    void select(int position);

    Game* games;
    int count;
    int* indices;
    int visible = 0;
    bool stars = false, card = false;
};
} // namespace nyx
