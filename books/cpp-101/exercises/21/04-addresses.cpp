// Chapter 21 example: printing addresses and sizes.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o addresses exercises/21/04-addresses.cpp
// Run:     ./addresses

#include <iostream>

int main() {
    int score = 50;
    int* pointer = &score;

    std::cout << "address of score:   " << &score << "\n";
    std::cout << "value of pointer:   " << pointer << "\n";
    std::cout << "address of pointer: " << &pointer << "\n";
    std::cout << "size of an int:     " << sizeof(score) << " bytes\n";
    std::cout << "size of a pointer:  " << sizeof(pointer) << " bytes\n";
    return 0;
}
