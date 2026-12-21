// Homework 13, problem 4 -- solution: Trim. A version that returns a
// new std::string.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o trim-copy exercises/13/homework/solutions/04-trim-copy.cpp
// Run:     ./trim-copy

#include <iostream>
#include <string>
#include <string_view>

std::string trimmed(std::string_view text) {
    std::size_t start = 0;
    while (start < text.size() && text[start] == ' ') {
        ++start;
    }
    std::size_t end = text.size();
    while (end > start && text[end - 1] == ' ') {
        --end;
    }
    return std::string{text.substr(start, end - start)};
}

int main() {
    std::cout << "[" << trimmed("  hello there ") << "]\n";
    std::cout << "[" << trimmed("none") << "]\n";
    std::cout << "[" << trimmed("   ") << "]\n";
    return 0;
}
