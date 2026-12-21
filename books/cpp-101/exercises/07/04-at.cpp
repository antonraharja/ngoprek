// Chapter 07 example: at() checks the position. It stops with an
// error, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o at exercises/07/04-at.cpp
// Run:     ./at

#include <iostream>
#include <string>

int main() {
    std::string word = "Keiko";
    std::cout << word.at(4) << "\n";
    std::cout << word.at(5) << "\n";
    std::cout << "not reached\n";
    return 0;
}
