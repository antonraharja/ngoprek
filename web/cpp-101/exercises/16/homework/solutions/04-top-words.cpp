// Homework 16, problem 4 -- solution: Top words.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o top-words exercises/16/homework/solutions/04-top-words.cpp
// Run:     ./top-words

#include <algorithm>
#include <iostream>
#include <map>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::map<std::string, int> counts;
    std::string word;
    while (std::cin >> word) {
        ++counts[word];
    }

    std::vector<std::pair<std::string, int>> entries(counts.begin(), counts.end());
    std::ranges::sort(entries, [](const auto& a, const auto& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    for (const auto& [text, count] : entries | std::views::take(3)) {
        std::cout << text << " " << count << "\n";
    }
    return 0;
}
