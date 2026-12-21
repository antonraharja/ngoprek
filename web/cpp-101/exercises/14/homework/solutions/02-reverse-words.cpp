// Homework 14, problem 2 -- solution: Words in reverse.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o reverse-words exercises/14/homework/solutions/02-reverse-words.cpp
// Run:     ./reverse-words

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> words;
    std::string word;
    while (std::cin >> word) {
        words.push_back(word);
    }

    for (std::size_t i = words.size(); i > 0; --i) {
        std::cout << words[i - 1] << " ";
    }
    std::cout << "\n";
    return 0;
}
