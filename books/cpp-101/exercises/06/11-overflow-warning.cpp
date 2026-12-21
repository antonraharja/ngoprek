// Chapter 06 example: an overflow the compiler can see. It compiles
// with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o overflow-warning exercises/06/11-overflow-warning.cpp
// Run:     ./overflow-warning

#include <iostream>

int main() {
    std::cout << 2147483647 + 1 << "\n";
    return 0;
}
