// Chapter 05 example: what happens when types do not match.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o conversions exercises/05/03-conversions.cpp
// Run:     ./conversions

#include <iostream>

int main() {
    int whole = 3.99;
    int negative = -3.99;
    double exact = 7;
    std::cout << whole << "\n";
    std::cout << negative << "\n";
    std::cout << exact << "\n";
    return 0;
}
