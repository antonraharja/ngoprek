// Chapter 28 example: an argument that must be a number.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o repeat exercises/28/08-repeat.cpp
// Run:     ./repeat

#include <charconv>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

std::optional<int> parse_int(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end) {
        return std::nullopt;
    }
    return value;
}

int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    if (arguments.size() != 2) {
        std::cerr << "usage: " << argv[0] << " COUNT TEXT\n";
        return 1;
    }
    std::optional<int> count = parse_int(arguments[0]);
    if (!count || *count < 1) {
        std::cerr << argv[0] << ": COUNT must be a whole number above 0, not " << arguments[0] << "\n";
        return 1;
    }
    for (int i = 0; i < *count; ++i) {
        std::cout << arguments[1] << "\n";
    }
    return 0;
}
