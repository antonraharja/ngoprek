// Chapter 18 example: std::clamp with mixed types. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o clamp-types exercises/18/10-clamp-types.cpp
// Run:     (does not compile)

#include <algorithm>
#include <iostream>

int main() {
    double temperature = 500;
    std::cout << std::clamp(temperature, 10, 30) << "\n";
    return 0;
}
