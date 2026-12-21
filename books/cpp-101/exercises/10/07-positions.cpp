// Chapter 10 example: a counting loop over the positions of a string.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o positions exercises/10/07-positions.cpp
// Run:     ./positions

#include <cstddef>
#include <iostream>
#include <string>

int main() {
    std::string word = "loop";

    for (std::size_t i = 0; i < word.size(); ++i) {
        std::cout << i << ": " << word[i] << "\n";
    }
    return 0;
}
