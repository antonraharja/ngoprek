// Chapter 27 example: a result that may be missing.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o optional exercises/27/01-optional.cpp
// Run:     ./optional

#include <charconv>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>

std::optional<int> parse_int(std::string_view text) {
    int value = 0;
    const char* end = text.data() + text.size();
    auto [stopped, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || stopped != end) {
        return std::nullopt;
    }
    return value;
}

int main() {
    for (const std::string text : {"42", "-7", "12abc", "", "99999999999"}) {
        if (std::optional<int> number = parse_int(text)) {
            std::cout << "[" << text << "] is " << *number << "\n";
        } else {
            std::cout << "[" << text << "] is not an int\n";
        }
    }
    std::cout << parse_int("oops").value_or(0) << "\n";
    return 0;
}
