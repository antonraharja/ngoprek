// Homework 22, problem 2: Hand over.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o hand-over exercises/22/homework/02-hand-over.cpp
// Run:     ./hand-over

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// TODO: a class Garage with park, which takes over a car, and leave,
// which gives the last one back, or nullptr when the garage is empty.

struct Car {
    std::string plate;
};

int main() {
    auto car = std::make_unique<Car>("D 1234 AB");
    std::cout << car->plate << "\n";
    return 0;
}
