// Chapter 29 example: why tests should not compare doubles with ==.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o float-compare exercises/29/01-float-compare.cpp
// Run:     ./float-compare

#include <cmath>
#include <iostream>

bool close_to(double a, double b) {
    return std::abs(a - b) < 1e-9;
}

int main() {
    double sum = 0.1 + 0.2;
    std::cout << std::boolalpha;
    std::cout << "0.1 + 0.2 == 0.3:         " << (sum == 0.3) << "\n";
    std::cout << "close_to(0.1 + 0.2, 0.3): " << close_to(sum, 0.3) << "\n";
    std::cout.precision(17);
    std::cout << "0.1 + 0.2 is " << sum << "\n";
    return 0;
}
