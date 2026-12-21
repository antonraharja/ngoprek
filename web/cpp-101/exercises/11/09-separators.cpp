// Chapter 11 example: a comma between values, not after the last one.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o separators exercises/11/09-separators.cpp
// Run:     ./separators

#include <iostream>

int main() {
    for (int i = 1; i <= 5; ++i) {
        std::cout << i << ", ";
    }
    std::cout << "\n";

    for (int i = 1; i <= 5; ++i) {
        if (i > 1) {
            std::cout << ", ";
        }
        std::cout << i;
    }
    std::cout << "\n";
    return 0;
}
