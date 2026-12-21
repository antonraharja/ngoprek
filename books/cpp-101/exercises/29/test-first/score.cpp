#include "score.h"

#include <charconv>
#include <stdexcept>
#include <string>

int parse_score(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end || value < 0 || value > 100) {
        throw std::invalid_argument("not a score: " + std::string(text));
    }
    return value;
}
