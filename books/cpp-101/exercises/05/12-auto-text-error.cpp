// Chapter 05 example: auto with quoted text does not make a
// std::string. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o auto-text-error exercises/05/12-auto-text-error.cpp
// Run:     ./auto-text-error

#include <iostream>

int main() {
    auto name = "Keiko";
    std::cout << name.size() << "\n";
    return 0;
}
