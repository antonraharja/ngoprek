// Chapter 25 example: the order in which the base and derived parts
// are made and destroyed.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o lifetime exercises/25/08-lifetime.cpp
// Run:     ./lifetime

#include <iostream>
#include <memory>

class Monster {
public:
    Monster() { std::cout << "Monster part made\n"; }
    virtual ~Monster() { std::cout << "Monster part destroyed\n"; }
};

class Dragon : public Monster {
public:
    Dragon() { std::cout << "Dragon part made\n"; }
    ~Dragon() { std::cout << "Dragon part destroyed\n"; }
};

int main() {
    std::unique_ptr<Monster> monster = std::make_unique<Dragon>();
    std::cout << "-- using the dragon --\n";
    return 0;
}
