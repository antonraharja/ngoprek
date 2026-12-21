// Homework 13, problem 1 -- solution: Add a bonus. A wrong attempt
// with two references. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o add-bonus-both exercises/13/homework/solutions/01-add-bonus-both.cpp
// Run:     (does not compile)

#include <iostream>

void add_bonus(int& score, int& bonus) {
    score += bonus;
}

int main() {
    int score = 100;
    add_bonus(score, 50);
    std::cout << score << "\n";
    return 0;
}
