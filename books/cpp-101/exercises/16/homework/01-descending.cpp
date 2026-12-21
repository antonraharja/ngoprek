// Homework 16, problem 1: Descending.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o descending exercises/16/homework/01-descending.cpp
// Run:     ./descending

#include <algorithm>
#include <functional>
#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> scores = {72, 95, 58, 88, 61};
    // TODO: sort from high to low and print the best three.
    std::cout << scores.size() << "\n";
    return 0;
}
