// Chapter 09 example: homework 1, wrong attempt: separate ifs without
// else.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grade-separate-ifs exercises/09/16-grade-separate-ifs.cpp
// Run:     ./grade-separate-ifs

#include <iostream>

int main() {
    int score = 0;
    std::cout << "Score: ";
    std::cin >> score;

    if (score >= 90) {
        std::cout << "A\n";
    }
    if (score >= 80) {
        std::cout << "B\n";
    }
    if (score >= 70) {
        std::cout << "C\n";
    }
    return 0;
}
