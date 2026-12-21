// Homework 19, problem 1: Money.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o money exercises/19/homework/01-money.cpp
// Run:     ./money

#include <iostream>

struct Money {
    long long cents = 0;
};

// TODO: operator+, operator* with an int, and operator<<.

int main() {
    Money price{1250};
    std::cout << price.cents << "\n";  // TODO: print it as 12.50
    return 0;
}
