// Chapter 06 example: round, floor, ceil and trunc, also for negative
// numbers.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o rounding exercises/06/09-rounding.cpp
// Run:     ./rounding

#include <cmath>
#include <iostream>

int main() {
    std::cout << "value  round  floor  ceil  trunc\n";
    std::cout << " 2.4   " << std::round(2.4) << "      " << std::floor(2.4) << "      "
              << std::ceil(2.4) << "     " << std::trunc(2.4) << "\n";
    std::cout << " 2.5   " << std::round(2.5) << "      " << std::floor(2.5) << "      "
              << std::ceil(2.5) << "     " << std::trunc(2.5) << "\n";
    std::cout << "-2.5  " << std::round(-2.5) << "     " << std::floor(-2.5) << "     "
              << std::ceil(-2.5) << "    " << std::trunc(-2.5) << "\n";

    double price = 12.3456;
    std::cout << "two decimals: " << std::round(price * 100) / 100 << "\n";
    return 0;
}
