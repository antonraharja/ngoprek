// Homework 16, problem 2: Checks.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o checks exercises/16/homework/02-checks.cpp
// Run:     ./checks

#include <algorithm>
#include <iostream>
#include <string>

bool is_strong(const std::string& password) {
    // TODO: at least 8 characters, at least one digit, no spaces.
    return password.size() >= 8;
}

int main() {
    std::cout << std::boolalpha;
    std::cout << is_strong("dragon77") << "\n";
    std::cout << is_strong("dragonfly") << "\n";
    std::cout << is_strong("dragon 77") << "\n";
    std::cout << is_strong("d7") << "\n";
    return 0;
}
