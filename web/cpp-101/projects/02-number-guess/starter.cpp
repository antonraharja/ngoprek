// Part 3 mini-project: Number Guess (starter).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o number-guess projects/02-number-guess/starter.cpp
// Run:     ./number-guess

#include <format>
#include <iostream>
#include <random>

int main() {
    constexpr int lowest = 1;
    constexpr int highest = 100;

    std::random_device device;
    std::mt19937 generator(device());
    std::uniform_int_distribution<int> pick(lowest, highest);
    int secret = pick(generator);

    std::cout << std::format("I picked a number from {} to {}.\n", lowest, highest);

    // TODO: ask for guesses until the player finds the number or has
    // no guesses left. Remove this line when you use secret yourself:
    std::cout << "(it is " << secret << ")\n";
    return 0;
}
