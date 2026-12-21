// Chapter 05 example: constexpr needs a value known while compiling.
// This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o constexpr-error exercises/05/11-constexpr-error.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    int lives = 3;
    constexpr int max_lives = lives * 2;
    std::cout << max_lives << "\n";
    return 0;
}
