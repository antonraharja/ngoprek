// Homework 21, problem 2 -- solution: Longest word.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o longest exercises/21/homework/solutions/02-longest.cpp
// Run:     ./longest

#include <iostream>
#include <string>
#include <vector>

const std::string* longest(const std::vector<std::string>& words) {
    const std::string* best = nullptr;
    for (const std::string& word : words) {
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
    if (longest({}) == nullptr) {
        std::cout << "no words\n";
    }
    return 0;
}
