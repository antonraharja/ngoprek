// Chapter 09 example: a switch with every break missing. It compiles
// with warnings, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o fallthrough exercises/09/10-fallthrough.cpp
// Run:     ./fallthrough

#include <iostream>

int main() {
    char key = ' ';
    std::cout << "Move (w/a/s/d): ";
    std::cin >> key;

    switch (key) {
    case 'w':
        std::cout << "up\n";
    case 's':
        std::cout << "down\n";
    case 'a':
    case 'd':
        std::cout << "sideways\n";
    default:
        std::cout << "unknown key\n";
    }
    return 0;
}
