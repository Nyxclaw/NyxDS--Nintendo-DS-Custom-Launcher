#pragma once
#include "catalog.hpp"

namespace nyx {
std::string_view basenameOf(std::string_view path);
bool titleLess(const Game& a, const Game& b);
bool matchesTitle(std::string_view path, std::string_view query, bool prefix = false);
} // namespace nyx
