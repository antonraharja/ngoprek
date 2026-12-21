// Chapter 18 example: a class that hides how random numbers are made.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dice exercises/18/03-dice.cpp
// Run:     ./dice

#include <iostream>
#include <random>

class Dice {
public:
    explicit Dice(int sides) : distribution_(1, sides) {}

    int roll() { return distribution_(generator_); }

private:
    std::mt19937 generator_{std::random_device{}()};
    std::uniform_int_distribution<int> distribution_;
};

int main() {
    Dice die(6);
    Dice big_die(20);
    std::cout << die.roll() << " " << die.roll() << " " << big_die.roll() << "\n";
    return 0;
}
