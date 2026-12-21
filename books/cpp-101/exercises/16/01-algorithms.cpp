// Chapter 16 example: sort, find, count, max_element and accumulate.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o algorithms exercises/16/01-algorithms.cpp
// Run:     ./algorithms

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> scores = {72, 95, 58, 88, 95};

    std::ranges::sort(scores);
    for (int score : scores) {
        std::cout << score << " ";
    }
    std::cout << "\n";

    std::cout << "highest: " << std::ranges::max(scores) << "\n";
    std::cout << "95 appears " << std::ranges::count(scores, 95) << " times\n";
    std::cout << "sum: " << std::accumulate(scores.begin(), scores.end(), 0) << "\n";

    auto found = std::ranges::find(scores, 88);
    if (found != scores.end()) {
        std::cout << "found " << *found << "\n";
    }
    return 0;
}
