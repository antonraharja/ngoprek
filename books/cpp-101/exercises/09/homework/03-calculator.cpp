// Homework 09, problem 3: Calculator. One operation on two numbers.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o calculator exercises/09/homework/03-calculator.cpp
// Run:     ./calculator

#include <iostream>

int main() {
    double left = 0;
    char operation = ' ';
    double right = 0;

    std::cout << "Calculate: ";
    std::cin >> left >> operation >> right;

    // TODO: use switch for + - * and /. Handle division by zero and an
    // unknown operation.
    std::cout << "TODO\n";
    return 0;
}
