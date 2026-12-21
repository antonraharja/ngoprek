#pragma once

#include <string>
#include <string_view>
#include <vector>

// Splits a text at each separator. "a,,b" has an empty part.
std::vector<std::string> split(std::string_view text, char separator);
