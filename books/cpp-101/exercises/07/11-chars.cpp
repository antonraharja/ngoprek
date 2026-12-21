// Chapter 07 example: changing the case of one character with
// <cctype>.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o chars exercises/07/11-chars.cpp
// Run:     ./chars

#include <cctype>
#include <iostream>
#include <string>

int main() {
    std::string name = "budi";

    name[0] = static_cast<char>(std::toupper(name[0]));
    std::cout << name << "\n";

    char last = static_cast<char>(std::toupper(name.back()));
    std::cout << last << "\n";
    std::cout << std::toupper('x') << "\n";
    return 0;
}
