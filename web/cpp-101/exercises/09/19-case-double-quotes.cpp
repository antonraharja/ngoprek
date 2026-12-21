// Chapter 09 example: homework 3, wrong attempt: case "+" with double
// quotes. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o case-double-quotes exercises/09/19-case-double-quotes.cpp
// Run:     ./case-double-quotes

#include <iostream>

int main() {
    char operation = '+';

    switch (operation) {
    case "+":
        std::cout << "plus\n";
        break;
    default:
        std::cout << "something else\n";
        break;
    }
    return 0;
}
