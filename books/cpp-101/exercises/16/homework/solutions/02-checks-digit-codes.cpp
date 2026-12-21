// Homework 16, problem 2 -- solution: Checks. A wrong attempt that
// compares characters with the numbers 0 and 9.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o checks-digit-codes exercises/16/homework/solutions/02-checks-digit-codes.cpp
// Run:     ./checks-digit-codes

#include <algorithm>
#include <iostream>
#include <string>

bool has_digit(const std::string& password) {
    return std::ranges::any_of(password, [](char c) { return c >= 0 && c <= 9; });
}

int main() {
    std::cout << std::boolalpha;
    std::cout << has_digit("dragon77") << "\n";
    std::cout << "'7' has the code " << static_cast<int>('7') << "\n";
    return 0;
}
