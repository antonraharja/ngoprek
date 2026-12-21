// Chapter 16 example: how strings sort, and sorting by a member of a
// pair.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sort-text exercises/16/06-sort-text.cpp
// Run:     ./sort-text

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> words = {"banana", "Zebra", "apple", "10", "9"};
    std::ranges::sort(words);
    for (const std::string& word : words) {
        std::cout << word << " ";
    }
    std::cout << "\n";

    std::ranges::sort(words, std::ranges::greater());
    for (const std::string& word : words) {
        std::cout << word << " ";
    }
    std::cout << "\n";
    return 0;
}
