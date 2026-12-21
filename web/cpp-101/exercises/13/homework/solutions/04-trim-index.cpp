// Homework 13, problem 4 -- solution: Trim. A wrong attempt that
// reads a character of an empty view.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o trim-index exercises/13/homework/solutions/04-trim-index.cpp
// Run:     ./trim-index

#include <iostream>
#include <string_view>

std::string_view trim(std::string_view text) {
    while (text[0] == ' ') {
        text.remove_prefix(1);
    }
    while (text[text.size() - 1] == ' ') {
        text.remove_suffix(1);
    }
    return text;
}

int main() {
    std::cout << "[" << trim("  hello there ") << "]\n";
    std::cout << "[" << trim("   ") << "]\n";
    return 0;
}
