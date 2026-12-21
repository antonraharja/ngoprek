// Chapter 25 example: a base class with data and a default behaviour.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o base-data exercises/25/02-base-data.cpp
// Run:     ./base-data

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Monster {
public:
    Monster(std::string name, int health) : name_(std::move(name)), health_(health) {}
    virtual ~Monster() = default;

    virtual int attack() const { return 5; }

    void hurt(int damage) { health_ -= damage; }
    bool alive() const { return health_ > 0; }
    const std::string& name() const { return name_; }

private:
    std::string name_;
    int health_;
};

class Slime : public Monster {
public:
    Slime() : Monster("Slime", 20) {}
};

class Dragon : public Monster {
public:
    Dragon() : Monster("Dragon", 120) {}
    int attack() const override { return 4 * Monster::attack(); }
};

int main() {
    std::vector<std::unique_ptr<Monster>> monsters;
    monsters.push_back(std::make_unique<Slime>());
    monsters.push_back(std::make_unique<Dragon>());

    for (const auto& monster : monsters) {
        monster->hurt(30);
        std::cout << monster->name() << " attacks with " << monster->attack()
                  << (monster->alive() ? "" : ", but it is defeated") << "\n";
    }
    return 0;
}
