// Homework 15, problem 4 -- solution: Anagrams. A wrong attempt that
// sorts the word itself. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o anagrams-sort-word exercises/15/homework/solutions/04-anagrams-sort-word.cpp
// Run:     ./anagrams-sort-word

#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> words = {"listen", "silent"};
    for (const std::string& word : words) {
        std::ranges::sort(word);
        std::cout << word << "\n";
    }
    return 0;
}
