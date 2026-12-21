// Chapter 15 example: counting with a map.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o count-words exercises/15/02-count-words.cpp
// Run:     ./count-words

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> counts;
    std::string word;
    while (std::cin >> word) {
        ++counts[word];
    }
    for (const auto& [text, count] : counts) {
        std::cout << text << " " << count << "\n";
    }
    return 0;
}
