// Homework 09, problem 3 -- solution: Calculator.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o calculator exercises/09/homework/solutions/03-calculator.cpp
// Run:     ./calculator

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
        break;
    case '-':
        std::cout << left - right << "\n";
        break;
    case '*':
        std::cout << left * right << "\n";
        break;
    case '/':
        if (right == 0) {
            std::cout << "cannot divide by zero\n";
        } else {
            std::cout << left / right << "\n";
        }
        break;
    default:
        std::cout << "unknown operation: " << operation << "\n";
        break;
    }
    return 0;
}
