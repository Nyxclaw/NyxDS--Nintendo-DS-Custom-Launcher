#pragma once
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace nyx {
constexpr std::size_t maxLine = 1024;
struct Game {
    std::string_view path;
    bool star = false;
    bool hidden = false;
};

enum class Error { ok, inventory, read, tooLong, encoding, header, fields, path, flags };
const char* message(Error error);
bool validPath(std::string_view path);

struct Result {
    Error error;
    std::size_t line;
    std::size_t matched;
};

// Returns 0 at EOF or a negative value on I/O error. Never exceed capacity.
using Read = int (*)(void* source, char* dst, int capacity);

// Inventory is owned by the caller, unique and sorted by exact UTF-8 bytes.
// Supply count bytes of separate scratch storage, one pending flag pair per game.
// No path from the catalog is opened, retained, or added to the inventory.
Result importCatalog(Read read, void* source, Game* games, std::size_t count,
                     std::uint8_t* scratch);
} // namespace nyx
