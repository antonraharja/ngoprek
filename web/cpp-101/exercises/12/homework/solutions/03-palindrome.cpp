// Homework 12, problem 3 -- solution: Palindrome.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o palindrome exercises/12/homework/solutions/03-palindrome.cpp
// Run:     ./palindrome

#include <iostream>
#include <string>

bool is_palindrome(const std::string& text) {
    for (std::size_t i = 0; i < text.size() / 2; ++i) {
        if (text[i] != text[text.size() - 1 - i]) {
            return false;
        }
    }
    return true;
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "level: " << is_palindrome("level") << "\n";
    std::cout << "noon: " << is_palindrome("noon") << "\n";
    std::cout << "lever: " << is_palindrome("lever") << "\n";
    std::cout << "a: " << is_palindrome("a") << "\n";
    return 0;
}
