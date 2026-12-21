// Homework 22, problem 1 -- solution: No more delete.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-delete exercises/22/homework/solutions/01-no-delete.cpp
// Run:     ./no-delete

#include <iostream>
#include <memory>
#include <string>

struct Player {
    std::string name;
    int lives = 3;
};

int main() {
    auto player = std::make_unique<Player>("Keiko");
    --player->lives;
    std::cout << player->name << " " << player->lives << "\n";
    return 0;
}
