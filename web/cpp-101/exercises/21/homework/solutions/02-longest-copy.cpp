// Homework 21, problem 2 -- solution: Longest word, a wrong attempt:
// the loop copies each word.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o longest-copy exercises/21/homework/solutions/02-longest-copy.cpp
// Run:     ./longest-copy

#include <iostream>
#include <string>
#include <vector>

const std::string* longest(const std::vector<std::string>& words) {
    const std::string* best = nullptr;
    for (std::string word : words) {  // a copy of each word
        if (best == nullptr || word.size() > best->size()) {
            best = &word;
        }
    }
    return best;
}

int main() {
    std::vector<std::string> words = {"tea", "pineapple", "rice"};
    if (const std::string* word = longest(words)) {
        std::cout << *word << "\n";
    }
    return 0;
}
