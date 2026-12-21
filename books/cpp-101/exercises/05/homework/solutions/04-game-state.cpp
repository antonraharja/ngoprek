// Homework 05, problem 4 -- solution: Game state.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o game-state exercises/05/homework/solutions/04-game-state.cpp
// Run:     ./game-state

#include <iostream>
#include <string>

int main() {
    constexpr int potion_price = 30;
    const std::string hero = "Arif";
    int gold = 50;
    int potions = 0;
    bool door_open = false;

    std::cout << std::boolalpha;
    std::cout << hero << ": gold " << gold << ", potions " << potions
              << ", door open " << door_open << "\n";

    gold = gold - potion_price;
    potions = potions + 1;
    std::cout << hero << ": gold " << gold << ", potions " << potions
              << ", door open " << door_open << "\n";

    gold = gold * 2;
    door_open = true;
    std::cout << hero << ": gold " << gold << ", potions " << potions
              << ", door open " << door_open << "\n";
    return 0;
}
