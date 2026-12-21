// Homework 09, problem 1 -- solution: Grade.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grade exercises/09/homework/solutions/01-grade.cpp
// Run:     ./grade

#include <iostream>

int main() {
    int score = 0;
    std::cout << "Score: ";
    std::cin >> score;

    if (score < 0 || score > 100) {
        std::cout << "Not a valid score\n";
    } else if (score >= 90) {
        std::cout << "A\n";
    } else if (score >= 80) {
        std::cout << "B\n";
    } else if (score >= 70) {
        std::cout << "C\n";
    } else {
        std::cout << "D\n";
    }
    return 0;
}
