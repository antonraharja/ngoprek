// Homework 22, problem 1: No more delete.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-delete exercises/22/homework/01-no-delete.cpp
// Run:     ./no-delete

#include <iostream>
#include <memory>
#include <string>

struct Player {
    std::string name;
    int lives = 3;
};

int main() {
    // TODO: use std::make_unique. Remove new and delete.
    Player* player = new Player{"Keiko"};
    --player->lives;
    std::cout << player->name << " " << player->lives << "\n";
    delete player;
    return 0;
}
