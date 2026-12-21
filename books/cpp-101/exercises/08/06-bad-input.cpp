// Chapter 08 example: what happens when the input does not fit the
// variable.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o bad-input exercises/08/06-bad-input.cpp
// Run:     ./bad-input

#include <iostream>

int main() {
    int first = 0;
    int second = 0;

    std::cout << "First number: ";
    std::cin >> first;
    std::cout << "Second number: ";
    std::cin >> second;

    std::cout << first << " + " << second << " = " << first + second << "\n";
    return 0;
}
