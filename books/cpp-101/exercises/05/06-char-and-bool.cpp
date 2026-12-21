// Chapter 05 example: a char is a small number, and a bool is 0 or 1.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o char-and-bool exercises/05/06-char-and-bool.cpp
// Run:     ./char-and-bool

#include <iostream>

int main() {
    char letter = 'A';
    char next = letter + 1;
    std::cout << letter << " " << next << "\n";
    std::cout << letter + 1 << "\n";

    bool from_five = 5;
    bool from_zero = 0;
    std::cout << from_five << " " << from_zero << "\n";
    std::cout << true + true << "\n";
    return 0;
}
