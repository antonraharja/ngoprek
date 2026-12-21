// Chapter 09 example: a variable created in a case without braces.
// This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o case-variable exercises/09/12-case-variable.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    int level = 1;

    switch (level) {
    case 1:
        int bonus = 10;
        std::cout << "bonus " << bonus << "\n";
        break;
    case 2:
        std::cout << "no bonus\n";
        break;
    }
    return 0;
}
