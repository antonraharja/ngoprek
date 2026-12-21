// Chapter 06 example: functions from <cmath>.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cmath exercises/06/03-cmath.cpp
// Run:     ./cmath

#include <cmath>
#include <iostream>
#include <numbers>

int main() {
    double radius = 2.5;
    std::cout << "area: " << std::numbers::pi * std::pow(radius, 2) << "\n";
    std::cout << "sqrt: " << std::sqrt(2.0) << "\n";
    std::cout << "round: " << std::round(2.6) << "\n";
    std::cout << "floor: " << std::floor(2.6) << "\n";
    std::cout << "abs: " << std::abs(-7) << "\n";
    return 0;
}
