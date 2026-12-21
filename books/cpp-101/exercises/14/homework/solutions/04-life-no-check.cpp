// Homework 14, problem 4 -- solution: Neighbours. A wrong attempt
// that reads outside the field.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o life-no-check exercises/14/homework/solutions/04-life-no-check.cpp
// Run:     ./life-no-check

#include <iostream>
#include <string>
#include <vector>

int count_mines(const std::vector<std::string>& field, int row, int column) {
    int count = 0;
    for (int r = row - 1; r <= row + 1; ++r) {
        for (int c = column - 1; c <= column + 1; ++c) {
            if (field[r][c] == '*') {
                ++count;
            }
        }
    }
    return count;
}

int main() {
    std::vector<std::string> field = {
        "*..*",
        "....",
        ".*..",
    };
    std::cout << count_mines(field, 1, 1) << "\n";
    std::cout << count_mines(field, 0, 1) << "\n";
    return 0;
}
