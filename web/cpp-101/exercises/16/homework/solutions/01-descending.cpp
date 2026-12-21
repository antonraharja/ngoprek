// Homework 16, problem 1 -- solution: Descending.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o descending exercises/16/homework/solutions/01-descending.cpp
// Run:     ./descending

#include <algorithm>
#include <functional>
#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> scores = {72, 95, 58, 88, 61};

    std::ranges::sort(scores, std::ranges::greater());
    for (int score : scores | std::views::take(3)) {
        std::cout << score << " ";
    }
    std::cout << "\n";
    return 0;
}
