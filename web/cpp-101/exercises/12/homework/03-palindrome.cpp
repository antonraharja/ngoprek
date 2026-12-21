// Homework 12, problem 3: Palindrome.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o palindrome exercises/12/homework/03-palindrome.cpp
// Run:     ./palindrome

#include <iostream>
#include <string>

bool is_palindrome(const std::string& text) {
    // TODO: return true if text reads the same backwards.
    return text.empty();
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "level: " << is_palindrome("level") << "\n";
    std::cout << "noon: " << is_palindrome("noon") << "\n";
    std::cout << "lever: " << is_palindrome("lever") << "\n";
    std::cout << "a: " << is_palindrome("a") << "\n";
    return 0;
}
