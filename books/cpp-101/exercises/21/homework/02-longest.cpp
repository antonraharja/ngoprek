// Homework 21, problem 2: Longest word.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o longest exercises/21/homework/02-longest.cpp
// Run:     ./longest

#include <iostream>
#include <string>
#include <vector>

const std::string* longest(const std::vector<std::string>& words) {
    // TODO: return a pointer to the longest word, or nullptr if there
    // are no words.
    return words.empty() ? nullptr : &words[0];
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
