// Chapter 09 example: homework 1, wrong attempt: the lowest grade is
// tested first.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grade-wrong-order exercises/09/15-grade-wrong-order.cpp
// Run:     ./grade-wrong-order

#include <iostream>

int main() {
    int score = 0;
    std::cout << "Score: ";
    std::cin >> score;

    if (score >= 70) {
        std::cout << "C\n";
    } else if (score >= 80) {
        std::cout << "B\n";
    } else if (score >= 90) {
        std::cout << "A\n";
    } else {
        std::cout << "D\n";
    }
    return 0;
}
