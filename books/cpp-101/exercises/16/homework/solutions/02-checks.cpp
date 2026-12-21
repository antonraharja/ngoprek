// Homework 16, problem 2 -- solution: Checks.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o checks exercises/16/homework/solutions/02-checks.cpp
// Run:     ./checks

#include <algorithm>
#include <iostream>
#include <string>

bool is_strong(const std::string& password) {
    auto is_digit = [](char c) { return c >= '0' && c <= '9'; };
    auto is_space = [](char c) { return c == ' '; };

    return password.size() >= 8 && std::ranges::any_of(password, is_digit) &&
           std::ranges::none_of(password, is_space);
}

int main() {
    std::cout << std::boolalpha;
    std::cout << is_strong("dragon77") << "\n";
    std::cout << is_strong("dragonfly") << "\n";
    std::cout << is_strong("dragon 77") << "\n";
    std::cout << is_strong("d7") << "\n";
    return 0;
}
