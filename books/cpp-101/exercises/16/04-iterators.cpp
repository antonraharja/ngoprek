// Chapter 16 example: iterators: begin, end, and the result of find.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o iterators exercises/16/04-iterators.cpp
// Run:     ./iterators

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {72, 95, 58, 88};

    auto first = scores.begin();
    std::cout << "first: " << *first << "\n";
    ++first;
    std::cout << "next: " << *first << "\n";

    auto found = std::ranges::find(scores, 58);
    if (found != scores.end()) {
        std::cout << "58 is at position " << found - scores.begin() << "\n";
    }

    auto missing = std::ranges::find(scores, 100);
    std::cout << "100 found: " << std::boolalpha << (missing != scores.end()) << "\n";

    auto best = std::ranges::max_element(scores);
    std::cout << "best " << *best << " at position " << best - scores.begin() << "\n";
    return 0;
}
