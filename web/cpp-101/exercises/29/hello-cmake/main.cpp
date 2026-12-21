// Chapter 29 example: a program built with CMake.
//
// Build: cmake -S . -B build && cmake --build build
// Run:   ./build/hello

#include "greeting.h"

#include <iostream>

int main() {
    std::cout << greeting("CMake") << "\n";
    return 0;
}
