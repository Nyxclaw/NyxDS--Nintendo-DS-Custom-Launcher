#pragma once
#include "storage.hpp"

namespace bridge {
// Bound to the inventory for a single boot. No I/O during list navigation.
enum class Step { none, opened, body, closed, verified, rotated, promoted };
class Store {
public:
    void load(archive::Inventory& data);
    bool change(const nyx::Game& game, bool inherit, Step stop = Step::none);
    bool pcStar(const nyx::Game& game) const { return base[&game-games]; }
    bool isLocal(const nyx::Game& game) const { return local[&game-games]; }
    const char* status() const { return banner; }
    const char* warning() const { return problem; }
    const nyx::Result& catalog() const { return result; }

private:
    nyx::Game* games = nullptr;
    int count = 0;
    bool base[archive::capacity]{}, local[archive::capacity]{};
    const char* source = nullptr;
    const char* banner = "BRIDGE 0.6";
    const char* problem = nullptr;
    nyx::Result result{};
    bool blocked = false;
    std::uint32_t checksum = 0;
    bool save(const nyx::Game& game, bool inherit, Step stop);
};
} // namespace bridge
