// Chapter 09 example: homework 3, wrong attempt: a missing break. It
// compiles with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o calculator-no-break exercises/09/18-calculator-no-break.cpp
// Run:     ./calculator-no-break

#include <iostream>

int main() {
    double left = 0;
    char operation = ' ';
    double right = 0;

    std::cout << "Calculate: ";
    std::cin >> left >> operation >> right;

    switch (operation) {
    case '+':
        std::cout << left + right << "\n";
    case '-':
        std::cout << left - right << "\n";
        break;
    default:
        std::cout << "unknown operation: " << operation << "\n";
        break;
    }
    return 0;
}
