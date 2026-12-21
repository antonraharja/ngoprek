// Chapter 09 example: homework 2, without parentheses. Correct, but
// it compiles with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o leap-no-parentheses exercises/09/17-leap-no-parentheses.cpp
// Run:     ./leap-no-parentheses

#include <iostream>

int main() {
    int year = 0;
    std::cout << "Year: ";
    std::cin >> year;

    bool leap = year % 4 == 0 && year % 100 != 0 || year % 400 == 0;

    std::cout << std::boolalpha << leap << "\n";
    return 0;
}
