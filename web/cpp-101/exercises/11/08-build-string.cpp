// Chapter 11 example: building a new string in a loop.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o build-string exercises/11/08-build-string.cpp
// Run:     ./build-string

#include <iostream>
#include <string>

int main() {
    std::string text = "Hello, World 2024";

    std::string digits;
    std::string shout;
    for (char letter : text) {
        if (letter >= '0' && letter <= '9') {
            digits += letter;
        }
        if (letter >= 'a' && letter <= 'z') {
            shout += static_cast<char>(letter - 'a' + 'A');
        } else {
            shout += letter;
        }
    }
    std::cout << "digits: " << digits << "\n";
    std::cout << "shout:  " << shout << "\n";
    return 0;
}
