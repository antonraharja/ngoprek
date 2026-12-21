// Chapter 11 example: a loop inside a loop.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grid exercises/11/02-grid.cpp
// Run:     ./grid

#include <format>
#include <iostream>

int main() {
    for (int row = 1; row <= 4; ++row) {
        for (int column = 1; column <= 5; ++column) {
            std::cout << std::format("{:>4}", row * column);
        }
        std::cout << "\n";
    }
    return 0;
}
