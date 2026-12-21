// Chapter 26 example: how the compiler finds T, and how to name it
// yourself.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o deduction exercises/26/05-deduction.cpp
// Run:     ./deduction

#include <iostream>
#include <string>

template <typename T>
T larger(const T& a, const T& b) {
    return a > b ? a : b;
}

int main() {
    std::cout << larger(3, 8) << "\n";                  // T is int
    std::cout << larger(2.5, 1.5) << "\n";              // T is double
    std::cout << larger(std::string("pear"), std::string("apple")) << "\n";
    std::cout << larger<double>(3, 2.5) << "\n";        // T named: double
    return 0;
}
