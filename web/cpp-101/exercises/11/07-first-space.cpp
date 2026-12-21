// Chapter 11 example: the search pattern with break, keeping the
// position.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o first-space exercises/11/07-first-space.cpp
// Run:     ./first-space

#include <cstddef>
#include <iostream>
#include <string>

int main() {
    std::string text;
    std::cout << "Text: ";
    std::getline(std::cin, text);

    bool found = false;
    std::size_t position = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] == ' ') {
            found = true;
            position = i;
            break;
        }
    }

    if (found) {
        std::cout << "first word: " << text.substr(0, position) << "\n";
    } else {
        std::cout << "only one word\n";
    }
    return 0;
}
