// Chapter 13 example: std::string_view accepts any kind of text.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o string-view exercises/13/04-string-view.cpp
// Run:     ./string-view

#include <iostream>
#include <string>
#include <string_view>

bool is_command(std::string_view text) {
    return text.starts_with('/');
}

int main() {
    std::string typed = "/help me";
    std::cout << std::boolalpha;
    std::cout << is_command(typed) << "\n";
    std::cout << is_command("hello") << "\n";
    return 0;
}
