// Chapter 27 example: what std::from_chars reports for different
// texts.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o from-chars exercises/27/05-from-chars.cpp
// Run:     ./from-chars

#include <charconv>
#include <format>
#include <iostream>
#include <string>
#include <string_view>

std::string describe(std::errc error) {
    if (error == std::errc{}) {
        return "ok";
    }
    if (error == std::errc::invalid_argument) {
        return "no number";
    }
    if (error == std::errc::result_out_of_range) {
        return "too large";
    }
    return "other";
}

int main() {
    std::cout << std::format("{:<14}{:<11}{:<7}{}\n", "text", "error", "value", "characters read");
    for (std::string_view text : {"42", "-7", "12abc", "", " 5", "99999999999"}) {
        int value = 0;
        const char* end = text.data() + text.size();
        auto [stopped, error] = std::from_chars(text.data(), end, value);
        std::cout << std::format("{:<14}{:<11}{:<7}{}\n", "[" + std::string(text) + "]",
                                 describe(error), value, stopped - text.data());
    }
    return 0;
}
