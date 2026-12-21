// Homework 27, problem 1: Safe division.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o safe-divide exercises/27/homework/01-safe-divide.cpp
// Run:     ./safe-divide

#include <iostream>

// TODO: return a std::optional<int>, empty when b is 0.
int divide(int a, int b) {
    return a / b;
}

int main() {
    std::cout << divide(10, 3) << "\n";
    return 0;
}
