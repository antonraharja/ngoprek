#pragma once

#include <string_view>

// Reads a score from 0 to 100. Throws std::invalid_argument for anything
// else: no number, more than a number, or a number outside 0 to 100.
int parse_score(std::string_view text);
