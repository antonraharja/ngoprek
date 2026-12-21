// Chapter 14 example: a vector of vectors, and std::array.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grid exercises/14/04-grid.cpp
// Run:     ./grid

#include <array>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::vector<char>> board(3, std::vector<char>(3, '.'));
    board[0][2] = 'X';
    board[1][1] = 'O';
    for (const auto& row : board) {
        for (char cell : row) {
            std::cout << cell << " ";
        }
        std::cout << "\n";
    }

    const std::array<std::string, 3> medals = {"gold", "silver", "bronze"};
    for (std::size_t i = 0; i < medals.size(); ++i) {
        std::cout << i + 1 << ". " << medals[i] << "\n";
    }
    return 0;
}
