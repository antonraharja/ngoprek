// Chapter 25 example: what goes wrong when the base destructor is not
// virtual.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o forgotten-destructor exercises/25/09-forgotten-destructor.cpp
// Run:     ./forgotten-destructor

#include <iostream>
#include <memory>

class Monster {
public:
    Monster() { std::cout << "Monster part made\n"; }
    ~Monster() { std::cout << "Monster part destroyed\n"; }  // not virtual
    virtual int attack() const { return 5; }
};

class Dragon : public Monster {
public:
    Dragon() { std::cout << "Dragon part made\n"; }
    ~Dragon() { std::cout << "Dragon part destroyed\n"; }
    int attack() const override { return 20; }
};

int main() {
    std::unique_ptr<Monster> monster = std::make_unique<Dragon>();
    std::cout << "-- using the dragon --\n";
    return 0;
}
