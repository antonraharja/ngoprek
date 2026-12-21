// Chapter 10 example: for loops that count up and in steps, and one
// over a string.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o for exercises/10/02-for.cpp
// Run:     ./for

#include <iostream>
#include <string>

int main() {
    for (int i = 1; i <= 5; ++i) {
        std::cout << i << " ";
    }
    std::cout << "\n";

    for (int i = 10; i >= 0; i -= 5) {
        std::cout << i << " ";
    }
    std::cout << "\n";

    std::string word = "code";
    for (char letter : word) {
        std::cout << letter << "-";
    }
    std::cout << "\n";
    return 0;
}
