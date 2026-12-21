// Homework 15, problem 2 -- solution: Letter count. A wrong attempt
// that counts the spaces too.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o letter-count-spaces exercises/15/homework/solutions/02-letter-count-spaces.cpp
// Run:     ./letter-count-spaces

#include <iostream>
#include <map>
#include <string>

int main() {
    std::string text;
    std::getline(std::cin, text);

    std::map<char, int> counts;
    for (char letter : text) {
        ++counts[letter];
    }
    for (const auto& [letter, count] : counts) {
        std::cout << letter << ": " << std::string(count, '*') << "\n";
    }
    return 0;
}
