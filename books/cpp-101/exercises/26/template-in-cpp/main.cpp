// Chapter 26 example: a template body in a .cpp file. This program
// compiles, but it does not link, on purpose.
//
// Build: g++ -std=c++20 -Wall -Wextra -pedantic -o largest main.cpp largest.cpp

#include "largest.h"

#include <iostream>
#include <vector>

int main() {
    std::cout << largest(std::vector<int>{4, 9, 2}) << "\n";
    return 0;
}
