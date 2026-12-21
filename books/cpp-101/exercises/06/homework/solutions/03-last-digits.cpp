// Homework 06, problem 3 -- solution: Last digits.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o last-digits exercises/06/homework/solutions/03-last-digits.cpp
// Run:     ./last-digits

#include <iostream>

int main() {
    int code = 4827;

    std::cout << code % 10 << "\n";
    code /= 10;
    std::cout << code % 10 << "\n";
    code /= 10;
    std::cout << code % 10 << "\n";
    code /= 10;
    std::cout << code % 10 << "\n";
    return 0;
}
