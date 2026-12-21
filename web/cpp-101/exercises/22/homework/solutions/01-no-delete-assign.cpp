// Homework 22, problem 1 -- solution: No more delete, a wrong
// attempt: = new. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-delete-assign exercises/22/homework/solutions/01-no-delete-assign.cpp
// Run:     ./no-delete-assign

#include <iostream>
#include <memory>
#include <string>

struct Player {
    std::string name;
    int lives = 3;
};

int main() {
    std::unique_ptr<Player> player = new Player{"Keiko"};
    --player->lives;
    std::cout << player->name << " " << player->lives << "\n";
    return 0;
}
