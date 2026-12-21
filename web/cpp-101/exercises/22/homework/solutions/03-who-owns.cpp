// Homework 22, problem 3 -- solution: Who owns it?
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o who-owns exercises/22/homework/solutions/03-who-owns.cpp
// Run:     ./who-owns

#include <iostream>
#include <memory>
#include <string>

struct Enemy {
    std::string name;
    int health = 30;
};

void report(const Enemy& enemy) {
    std::cout << enemy.name << " " << enemy.health << "\n";
}

int main() {
    auto enemy = std::make_unique<Enemy>("Slime");
    report(*enemy);
    return 0;
}
