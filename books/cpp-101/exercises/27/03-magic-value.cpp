// Chapter 27 example: why -1 as a sign for "no result" is a trap.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o magic-value exercises/27/03-magic-value.cpp
// Run:     ./magic-value

#include <charconv>
#include <iostream>
#include <string_view>

// Returns -1 when the text is not a number.
int parse_or_minus_one(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end) {
        return -1;
    }
    return value;
}

int main() {
    std::cout << parse_or_minus_one("25") << "\n";
    std::cout << parse_or_minus_one("abc") << "\n";
    std::cout << parse_or_minus_one("-1") << "\n";
    return 0;
}
