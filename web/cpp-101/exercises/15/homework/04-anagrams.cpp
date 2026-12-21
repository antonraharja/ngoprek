// Homework 15, problem 4: Anagrams.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o anagrams exercises/15/homework/04-anagrams.cpp
// Run:     ./anagrams

#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> words = {"listen", "stone", "silent", "notes", "apple", "onset"};
    // TODO: print each group of anagrams on its own line.
    std::cout << words.size() << " words\n";
    return 0;
}
