// Chapter 06 example: the arithmetic operators.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o arithmetic exercises/06/01-arithmetic.cpp
// Run:     ./arithmetic

#include <iostream>

int main() {
    std::cout << 7 + 2 << "\n";
    std::cout << 7 - 2 << "\n";
    std::cout << 7 * 2 << "\n";
    std::cout << 7 / 2 << "\n";
    std::cout << 7 % 2 << "\n";
    std::cout << 7.0 / 2 << "\n";
    std::cout << 2 + 3 * 4 << "\n";
    std::cout << (2 + 3) * 4 << "\n";
    return 0;
}
