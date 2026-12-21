// Homework 11, problem 2 -- solution: Chessboard.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o chessboard exercises/11/homework/solutions/02-chessboard.cpp
// Run:     ./chessboard

#include <iostream>

int main() {
    constexpr int size = 8;
    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            if ((row + column) % 2 == 0) {
                std::cout << "#";
            } else {
                std::cout << ".";
            }
        }
        std::cout << "\n";
    }
    return 0;
}
