// Chapter 06 example: ^ is not a power operator.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o caret exercises/06/10-caret.cpp
// Run:     ./caret

#include <cmath>
#include <iostream>

int main() {
    int x = 5;
    std::cout << "x ^ 2:          " << (x ^ 2) << "\n";
    std::cout << "x * x:          " << x * x << "\n";
    std::cout << "std::pow(x, 2): " << std::pow(x, 2) << "\n";
    return 0;
}
