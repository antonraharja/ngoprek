// Chapter 25 example: copying a derived object into a base object
// loses the derived part.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o slicing exercises/25/07-slicing.cpp
// Run:     ./slicing

#include <iostream>

class Monster {
public:
    virtual ~Monster() = default;
    virtual int attack() const { return 5; }
};

class Dragon : public Monster {
public:
    int attack() const override { return 20; }
};

void by_reference(const Monster& monster) {
    std::cout << "by reference: " << monster.attack() << "\n";
}

void by_value(Monster monster) {
    std::cout << "by value:     " << monster.attack() << "\n";
}

int main() {
    Dragon dragon;
    by_reference(dragon);
    by_value(dragon);

    Monster copy = dragon;
    std::cout << "copy:         " << copy.attack() << "\n";
    return 0;
}
