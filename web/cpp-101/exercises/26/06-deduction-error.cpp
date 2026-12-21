// Chapter 26 example: two different answers for T. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o deduction-error exercises/26/06-deduction-error.cpp
// Run:     (does not compile)

#include <iostream>

template <typename T>
T larger(const T& a, const T& b) {
    return a > b ? a : b;
}

int main() {
    std::cout << larger(3, 2.5) << "\n";
    return 0;
}
