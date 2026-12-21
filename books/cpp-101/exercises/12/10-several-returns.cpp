// Chapter 12 example: a function with several return statements.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o several-returns exercises/12/10-several-returns.cpp
// Run:     ./several-returns

#include <iostream>

char letter_grade(int score) {
    if (score >= 90) {
        return 'A';
    }
    if (score >= 80) {
        return 'B';
    }
    if (score >= 70) {
        return 'C';
    }
    return 'D';
}

int main() {
    for (int score : {95, 80, 79, 12}) {
        std::cout << score << " -> " << letter_grade(score) << "\n";
    }
    return 0;
}
