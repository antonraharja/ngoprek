// Chapter 13 example: returning a new value, or changing the caller's
// variable.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o return-or-change exercises/13/08-return-or-change.cpp
// Run:     ./return-or-change

#include <iostream>

int with_bonus(int score, int bonus) {
    return score + bonus;
}

void add_bonus(int& score, int bonus) {
    score += bonus;
}

int main() {
    int a = 100;
    a = with_bonus(a, 50);
    int b = 100;
    add_bonus(b, 50);
    int c = with_bonus(100, 50);
    std::cout << a << " " << b << " " << c << "\n";
    return 0;
}
