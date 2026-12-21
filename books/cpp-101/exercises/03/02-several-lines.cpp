// Chapter 03 example: several statements, several pieces.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o several-lines exercises/03/02-several-lines.cpp
// Run:     ./several-lines

#include <iostream>

int main() {
    std::cout << "First line\n";
    std::cout << "Same " << "line\n";
    std::cout << "Score: " << 10 + 5 << "\n";
    std::cout << "Two\nlines from one string\n";
    return 0;
}
