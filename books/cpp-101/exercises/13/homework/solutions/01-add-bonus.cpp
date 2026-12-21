// Homework 13, problem 1 -- solution: Add a bonus.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o add-bonus exercises/13/homework/solutions/01-add-bonus.cpp
// Run:     ./add-bonus

#include <iostream>

void add_bonus(int& score, int bonus) {
    score += bonus;
}

int main() {
    int score = 100;
    add_bonus(score, 50);
    std::cout << score << "\n";
    return 0;
}
