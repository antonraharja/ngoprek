// Chapter 08 example: 9 / 5 in parentheses is integer division, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o temperature-int-division exercises/08/12-temperature-int-division.cpp
// Run:     ./temperature-int-division

#include <format>
#include <iostream>

int main() {
    double celsius = 0;
    std::cout << "Celsius: ";
    std::cin >> celsius;

    double wrong = celsius * (9 / 5) + 32;
    double right = celsius * 9 / 5 + 32;

    std::cout << std::format("wrong {:.1f}, right {:.1f}\n", wrong, right);
    return 0;
}
