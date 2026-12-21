// Homework 25, problem 1 -- solution: Animals, a wrong attempt:
// public is missing. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o animals-wrong exercises/25/homework/solutions/01-animals-wrong.cpp
// Run:     (does not compile)

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Animal {
public:
    virtual ~Animal() = default;
    virtual std::string sound() const = 0;
};

class Cat : Animal {
public:
    std::string sound() const override { return "meow"; }
};

int main() {
    std::vector<std::unique_ptr<Animal>> farm;
    farm.push_back(std::make_unique<Cat>());
    for (const auto& animal : farm) {
        std::cout << animal->sound() << "\n";
    }
    return 0;
}
