// Homework 13, problem 4: Trim.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o trim exercises/13/homework/04-trim.cpp
// Run:     ./trim

#include <iostream>
#include <string>
#include <string_view>

std::string_view trim(std::string_view text) {
    // TODO: return text without the spaces at its start and end.
    return text;
}

int main() {
    std::cout << "[" << trim("  hello there ") << "]\n";
    std::cout << "[" << trim("none") << "]\n";
    std::cout << "[" << trim("   ") << "]\n";
    return 0;
}
