#pragma once
#include "library.hpp"
#include <dirent.h>

namespace archive {
constexpr int capacity = 1000;
constexpr int depthLimit = 16;
constexpr int pathLimit = nyx::maxLine - 4;

enum class Status { ready, scanning, noCard, noFolder, incomplete };

// Stable paths, in exact byte order, with a separate order for presentation.
// Allocate once in static storage on DS, never on the ARM9 stack.
struct Inventory {
    nyx::Game games[capacity];
    int order[capacity], visible[capacity];
    std::uint8_t matches[capacity];
    char names[capacity * (pathLimit+1)];
    int count = 0, used = 0;
    Status status = Status::scanning;
    void sort();
};

class Scan {
public:
    Scan(Inventory& target, const char* root);
    ~Scan();
    Scan(const Scan&) = delete;
    Scan& operator=(const Scan&) = delete;
    bool batch(int budget = 16);
private:
    Inventory& data;
    DIR* dirs[depthLimit+1]{};
    int lengths[depthLimit+1]{};
    int level = -1, prefix = 0;
    char path[pathLimit+64]{};
    bool partial = false, found = false;
    void entry(const dirent& item);
};

bool available(const char* root, const nyx::Game& game);
} // namespace archive
