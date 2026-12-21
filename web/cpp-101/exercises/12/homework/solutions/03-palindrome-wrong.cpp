// Homework 12, problem 3 -- solution: Palindrome. A wrong attempt
// that returns true too early.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o palindrome-wrong exercises/12/homework/solutions/03-palindrome-wrong.cpp
// Run:     ./palindrome-wrong

#include <iostream>
#include <string>

bool is_palindrome(const std::string& text) {
    for (std::size_t i = 0; i < text.size() / 2; ++i) {
        if (text[i] != text[text.size() - 1 - i]) {
            return false;
        }
        return true;
    }
    return true;
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "level: " << is_palindrome("level") << "\n";
    std::cout << "lexal: " << is_palindrome("lexal") << "\n";
    return 0;
}
