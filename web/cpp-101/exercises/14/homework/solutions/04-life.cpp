// Homework 14, problem 4 -- solution: Neighbours.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o life exercises/14/homework/solutions/04-life.cpp
// Run:     ./life

#include <iostream>
#include <string>
#include <vector>

int count_mines(const std::vector<std::string>& field, int row, int column) {
    int rows = static_cast<int>(field.size());
    int columns = static_cast<int>(field[0].size());
    int count = 0;
    for (int r = row - 1; r <= row + 1; ++r) {
        for (int c = column - 1; c <= column + 1; ++c) {
            bool inside = r >= 0 && r < rows && c >= 0 && c < columns;
            if (inside && field[r][c] == '*') {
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
    int rows = static_cast<int>(field.size());
    int columns = static_cast<int>(field[0].size());

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (field[row][column] == '*') {
                std::cout << '*';
            } else {
                std::cout << count_mines(field, row, column);
            }
        }
        std::cout << "\n";
    }
    return 0;
}
