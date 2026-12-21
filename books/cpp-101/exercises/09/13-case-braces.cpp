// Chapter 09 example: braces give a variable in a case its own block.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o case-braces exercises/09/13-case-braces.cpp
// Run:     ./case-braces

#include <iostream>

int main() {
    int level = 1;

    switch (level) {
    case 1: {
        int bonus = 10;
        std::cout << "bonus " << bonus << "\n";
        break;
    }
    case 2:
        std::cout << "no bonus\n";
        break;
    default:
        std::cout << "unknown level\n";
        break;
    }
    return 0;
}
