// Homework 22, problem 3: Who owns it?
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o who-owns exercises/22/homework/03-who-owns.cpp
// Run:     ./who-owns

#include <iostream>
#include <memory>
#include <string>

struct Enemy {
    std::string name;
    int health = 30;
};

// TODO: this function only looks at the enemy. Change its parameter.
void report(std::shared_ptr<Enemy> enemy) {
    std::cout << enemy->name << " " << enemy->health << "\n";
}

int main() {
    // TODO: there is only one owner.
    std::shared_ptr<Enemy> enemy = std::make_shared<Enemy>("Slime");
    report(enemy);
    return 0;
}
