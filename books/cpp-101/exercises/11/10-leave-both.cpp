// Chapter 11 example: leaving two nested loops with a flag.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o leave-both exercises/11/10-leave-both.cpp
// Run:     ./leave-both

#include <iostream>

int main() {
    bool found = false;
    for (int row = 1; row <= 9 && !found; ++row) {
        for (int column = 1; column <= 9; ++column) {
            if (row * column == 24) {
                std::cout << row << " x " << column << " = 24\n";
                found = true;
                break;
            }
        }
    }
    return 0;
}
