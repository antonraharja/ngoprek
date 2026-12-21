// Chapter 12 example: a function that prints cannot give its result
// to the caller. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o print-or-return exercises/12/05-print-or-return.cpp
// Run:     (does not compile)

#include <iostream>

void print_area(double width, double height) {
    std::cout << width * height << "\n";
}

int main() {
    double total = print_area(4.5, 3) + print_area(2, 2);
    std::cout << total << "\n";
    return 0;
}
