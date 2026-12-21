// Homework 24, problem 1: Grid. It should print three rows of dots.
// Use AddressSanitizer.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grid exercises/24/homework/01-grid.cpp
// Run:     ./grid

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<int> widths = {4, 4, 4};
    for (std::size_t i = 1; i <= widths.size(); ++i) {
        std::cout << std::string(widths[i], '.') << "\n";
    }
    return 0;
}
