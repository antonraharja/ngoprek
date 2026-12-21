// Chapter 04 example: a missing closing brace. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-brace exercises/04/06-missing-brace.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    std::cout << "Loading...\n";
    std::cout << "Ready.\n";
    return 0;
