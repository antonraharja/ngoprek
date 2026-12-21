// Chapter 11 example: homework 2, wrong attempt: only the column
// decides.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o chessboard-stripes exercises/11/14-chessboard-stripes.cpp
// Run:     ./chessboard-stripes

#include <iostream>

int main() {
    constexpr int size = 8;
    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            if (column % 2 == 0) {
                std::cout << "#";
            } else {
                std::cout << ".";
            }
        }
        std::cout << "\n";
    }
    return 0;
}
