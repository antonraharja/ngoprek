// Chapter 05 example: changing a const. This file does not compile,
// on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-error exercises/05/04-const-error.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    const int max_lives = 5;
    max_lives = 6;
    std::cout << max_lives << "\n";
    return 0;
}
