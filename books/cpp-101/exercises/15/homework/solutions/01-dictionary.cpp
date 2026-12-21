// Homework 15, problem 1 -- solution: Dictionary.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dictionary exercises/15/homework/solutions/01-dictionary.cpp
// Run:     ./dictionary

#include <iostream>
#include <map>
#include <string>

int main() {
    const std::map<std::string, std::string> dictionary = {
        {"cat", "kucing"}, {"house", "rumah"}, {"water", "air"}};

    std::string word;
    while (std::cin >> word) {
        if (dictionary.contains(word)) {
            std::cout << word << " = " << dictionary.at(word) << "\n";
        } else {
            std::cout << word << " is not in the dictionary\n";
        }
    }
    return 0;
}
