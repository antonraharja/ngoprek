// Chapter 04 example: a missing semicolon. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-semicolon exercises/04/01-missing-semicolon.cpp
// Run:     ./missing-semicolon

#include <iostream>

int main() {
    std::cout << "Loading...\n"
    std::cout << "Ready.\n";
    return 0;
}
