// Homework 15, problem 2 -- solution: Letter count.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o letter-count exercises/15/homework/solutions/02-letter-count.cpp
// Run:     ./letter-count

#include <iostream>
#include <map>
#include <string>

int main() {
    std::string text;
    std::getline(std::cin, text);

    std::map<char, int> counts;
    for (char letter : text) {
        if (letter != ' ') {
            ++counts[letter];
        }
    }
    for (const auto& [letter, count] : counts) {
        std::cout << letter << ": " << std::string(count, '*') << "\n";
    }
    return 0;
}
