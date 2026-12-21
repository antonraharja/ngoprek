// Homework 12, problem 1 -- solution: Small functions.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o is-even exercises/12/homework/solutions/01-is-even.cpp
// Run:     ./is-even

#include <iostream>

bool is_even(int number) {
    return number % 2 == 0;
}

double celsius_to_fahrenheit(double celsius) {
    return celsius * 9 / 5 + 32;
}

int main() {
    std::cout << std::boolalpha;
    std::cout << is_even(4) << " " << is_even(7) << "\n";
    std::cout << celsius_to_fahrenheit(0) << " " << celsius_to_fahrenheit(100) << "\n";
    return 0;
}
