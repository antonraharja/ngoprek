// Homework 15, problem 4 -- solution: Anagrams.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o anagrams exercises/15/homework/solutions/04-anagrams.cpp
// Run:     ./anagrams

#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> words = {"listen", "stone", "silent", "notes", "apple", "onset"};

    std::map<std::string, std::vector<std::string>> groups;
    for (const std::string& word : words) {
        std::string key = word;
        std::ranges::sort(key);
        groups[key].push_back(word);
    }

    for (const auto& [key, group] : groups) {
        for (const std::string& word : group) {
            std::cout << word << " ";
        }
        std::cout << "\n";
    }
    return 0;
}
