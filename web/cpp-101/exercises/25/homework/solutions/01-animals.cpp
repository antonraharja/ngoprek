// Homework 25, problem 1 -- solution: Animals.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o animals exercises/25/homework/solutions/01-animals.cpp
// Run:     ./animals

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Animal {
public:
    virtual ~Animal() = default;
    virtual std::string sound() const = 0;
};

class Cat : public Animal {
public:
    std::string sound() const override { return "meow"; }
};

class Cow : public Animal {
public:
    std::string sound() const override { return "moo"; }
};

int main() {
    std::vector<std::unique_ptr<Animal>> farm;
    farm.push_back(std::make_unique<Cat>());
    farm.push_back(std::make_unique<Cow>());
    for (const auto& animal : farm) {
        std::cout << animal->sound() << "\n";
    }
    return 0;
}
