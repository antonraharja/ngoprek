// Chapter 10 example: going through a string from the back.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o backwards exercises/10/10-backwards.cpp
// Run:     ./backwards

#include <cstddef>
#include <iostream>
#include <string>

int main() {
    std::string word = "stressed";

    for (std::size_t i = word.size(); i > 0; --i) {
        std::cout << word[i - 1];
    }
    std::cout << "\n";
    return 0;
}
