// Homework 12, problem 1 -- solution: Small functions. A wrong
// attempt: 9 / 5 is integer division.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o celsius-wrong exercises/12/homework/solutions/01-celsius-wrong.cpp
// Run:     ./celsius-wrong

#include <iostream>

double celsius_to_fahrenheit(double celsius) {
    return celsius * (9 / 5) + 32;
}

int main() {
    std::cout << celsius_to_fahrenheit(0) << " " << celsius_to_fahrenheit(100) << "\n";
    return 0;
}
