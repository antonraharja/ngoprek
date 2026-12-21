// Chapter 05 example: creating the same variable twice. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o redefine-error exercises/05/08-redefine-error.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    int lives = 3;
    int lives = 2;
    std::cout << lives << "\n";
    return 0;
}
