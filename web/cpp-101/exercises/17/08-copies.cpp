// Chapter 17 example: a struct is copied like an int.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o copies exercises/17/08-copies.cpp
// Run:     ./copies

#include <iostream>
#include <string>

struct Player {
    std::string name;
    int health = 100;
};

void hit_copy(Player player) {
    player.health -= 30;
}

void hit(Player& player) {
    player.health -= 30;
}

int main() {
    Player keiko{"Keiko"};
    Player backup = keiko;  // a complete, separate copy

    hit_copy(keiko);
    std::cout << "after hit_copy: " << keiko.health << "\n";

    hit(keiko);
    std::cout << "after hit:      " << keiko.health << "\n";
    std::cout << "backup:         " << backup.health << "\n";
    return 0;
}
