// Homework 15, problem 1 -- solution: Dictionary. A wrong attempt
// that reads with [] and fills the map.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dictionary-brackets exercises/15/homework/solutions/01-dictionary-brackets.cpp
// Run:     ./dictionary-brackets

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, std::string> dictionary = {
        {"cat", "kucing"}, {"house", "rumah"}, {"water", "air"}};

    std::string word;
    while (std::cin >> word) {
        if (dictionary[word] != "") {
            std::cout << word << " = " << dictionary[word] << "\n";
        } else {
            std::cout << word << " is not in the dictionary\n";
        }
    }
    std::cout << dictionary.size() << " entries now\n";
    return 0;
}
