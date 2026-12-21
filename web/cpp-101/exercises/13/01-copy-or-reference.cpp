// Chapter 13 example: passing a copy, and passing a reference.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o copy-or-reference exercises/13/01-copy-or-reference.cpp
// Run:     ./copy-or-reference

#include <iostream>

void heal_copy(int health) {
    health += 20;
}

void heal(int& health) {
    health += 20;
}

int main() {
    int health = 50;
    heal_copy(health);
    std::cout << "after heal_copy: " << health << "\n";
    heal(health);
    std::cout << "after heal: " << health << "\n";
    return 0;
}
