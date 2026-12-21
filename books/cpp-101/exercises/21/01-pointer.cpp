// Chapter 21 example: a pointer holds the address of a variable.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o pointer exercises/21/01-pointer.cpp
// Run:     ./pointer

#include <iostream>

int main() {
    int score = 50;
    int* pointer = &score;

    std::cout << std::boolalpha;
    std::cout << "value: " << *pointer << "\n";
    *pointer = 80;
    std::cout << "score: " << score << "\n";

    int other = 7;
    pointer = &other;
    std::cout << "value: " << *pointer << "\n";

    pointer = nullptr;
    std::cout << "points at something: " << (pointer != nullptr) << "\n";
    return 0;
}
