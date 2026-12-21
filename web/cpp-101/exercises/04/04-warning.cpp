// Chapter 04 example: it compiles, with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o warning exercises/04/04-warning.cpp
// Run:     ./warning

#include <iostream>

int main() {
    int lives = 3;
    std::cout << "Lives: 3\n";
    return 0;
}
