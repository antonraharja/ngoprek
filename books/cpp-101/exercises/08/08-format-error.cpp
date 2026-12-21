// Chapter 08 example: a pattern with more {} than values. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o format-error exercises/08/08-format-error.cpp
// Run:     (does not compile)

#include <format>
#include <iostream>

int main() {
    std::cout << std::format("{} x {} = {}\n", 3, 12.5);
    return 0;
}
