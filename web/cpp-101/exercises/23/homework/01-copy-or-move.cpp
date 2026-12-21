// Homework 23, problem 1: Copy or move? Predict, then run.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o copy-or-move exercises/23/homework/01-copy-or-move.cpp
// Run:     ./copy-or-move

#include <iostream>
#include <string>
#include <utility>

struct Tracker {
    Tracker() = default;
    Tracker(const Tracker&) { std::cout << "copy\n"; }
    Tracker(Tracker&&) noexcept { std::cout << "move\n"; }  // noexcept: cannot fail
};

void by_value(Tracker) {}
void by_reference(const Tracker&) {}

int main() {
    Tracker a;
    std::cout << "1\n";
    Tracker b = a;
    std::cout << "2\n";
    Tracker c = std::move(a);
    std::cout << "3\n";
    by_value(b);
    std::cout << "4\n";
    by_value(std::move(b));
    std::cout << "5\n";
    by_reference(c);
    std::cout << "6\n";
    by_value(Tracker{});
    return 0;
}
