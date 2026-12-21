// Chapter 06 example: the order of operators, and division with
// negative numbers.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o order-and-signs exercises/06/05-order-and-signs.cpp
// Run:     ./order-and-signs

#include <iostream>

int main() {
    std::cout << 10 - 4 - 3 << "\n";
    std::cout << 100 / 10 / 2 << "\n";
    std::cout << 2 * 3 % 4 << "\n";
    std::cout << -7 / 2 << "\n";
    std::cout << -7 % 2 << "\n";
    std::cout << 7 % -2 << "\n";
    return 0;
}
