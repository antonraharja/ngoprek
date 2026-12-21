// Homework 16, problem 1 -- solution: Descending. A wrong attempt
// that sorts from low to high.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o descending-wrong exercises/16/homework/solutions/01-descending-wrong.cpp
// Run:     ./descending-wrong

#include <algorithm>
#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> scores = {72, 95, 58, 88, 61};

    std::ranges::sort(scores);
    for (int score : scores | std::views::take(3)) {
        std::cout << score << " ";
    }
    std::cout << "\n";
    return 0;
}
