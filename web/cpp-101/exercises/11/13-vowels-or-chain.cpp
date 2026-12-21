// Chapter 11 example: homework 1, wrong attempt: letter == 'a' ||
// 'e'. It compiles without a warning.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o vowels-or-chain exercises/11/13-vowels-or-chain.cpp
// Run:     ./vowels-or-chain

#include <iostream>
#include <string>

int main() {
    std::string text = "rhythm";

    int count = 0;
    for (char letter : text) {
        if (letter == 'a' || 'e' || 'i' || 'o' || 'u') {
            ++count;
        }
    }
    std::cout << count << " vowels in " << text << "\n";
    return 0;
}
