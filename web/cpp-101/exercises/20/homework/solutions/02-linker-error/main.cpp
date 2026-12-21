// Homework 20, problem 2 -- solution: Linker error.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o linker main.cpp area.cpp
// Run:     ./linker

#include "area.h"

#include <iostream>

int main() {
    std::cout << circle_area(2) << "\n";
    return 0;
}
