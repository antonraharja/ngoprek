// Homework 13, problem 4 -- solution: Trim.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o trim exercises/13/homework/solutions/04-trim.cpp
// Run:     ./trim

#include <iostream>
#include <string>
#include <string_view>

std::string_view trim(std::string_view text) {
    while (text.starts_with(' ')) {
        text.remove_prefix(1);
    }
    while (text.ends_with(' ')) {
        text.remove_suffix(1);
    }
    return text;
}

int main() {
    std::cout << "[" << trim("  hello there ") << "]\n";
    std::cout << "[" << trim("none") << "]\n";
    std::cout << "[" << trim("   ") << "]\n";
    return 0;
}
