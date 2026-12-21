// Chapter 12 example: each function has its own variables.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o scope exercises/12/09-scope.cpp
// Run:     ./scope

#include <iostream>

constexpr int max_health = 100;

int heal(int health) {
    int amount = 30;
    health += amount;
    if (health > max_health) {
        health = max_health;
    }
    return health;
}

int main() {
    int health = 80;
    int amount = 5;
    int healed = heal(health);
    std::cout << "health " << health << ", healed " << healed << ", amount " << amount << "\n";
    for (int i = 0; i < 2; ++i) {
        int step = i * 10;
        std::cout << "step " << step << "\n";
    }
    // step and i do not exist here any more.
    return 0;
}
