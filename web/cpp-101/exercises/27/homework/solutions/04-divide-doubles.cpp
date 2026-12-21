// Homework 27, problem 4 -- solution: Calculator: dividing a double
// by 0 does not throw.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o divide-doubles exercises/27/homework/solutions/04-divide-doubles.cpp
// Run:     ./divide-doubles

#include <iostream>

int main() {
    double zero = 0;
    std::cout << 8 / zero << "\n";
    std::cout << -8 / zero << "\n";
    return 0;
}
