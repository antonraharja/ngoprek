// Homework 24, problem 1 -- solution: Grid.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grid exercises/24/homework/solutions/01-grid.cpp
// Run:     ./grid

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<int> widths = {4, 4, 4};
    for (int width : widths) {
        std::cout << std::string(width, '.') << "\n";
    }
    return 0;
}
