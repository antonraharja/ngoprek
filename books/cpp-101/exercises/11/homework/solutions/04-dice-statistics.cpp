// Homework 11, problem 4 -- solution: Dice statistics.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dice-statistics exercises/11/homework/solutions/04-dice-statistics.cpp
// Run:     ./dice-statistics

#include <format>
#include <iostream>
#include <random>

int main() {
    constexpr int throws = 100'000;

    std::random_device device;
    std::mt19937 generator(device());
    std::uniform_int_distribution<int> die(1, 6);

    int sevens = 0;
    for (int i = 0; i < throws; ++i) {
        if (die(generator) + die(generator) == 7) {
            ++sevens;
        }
    }
    std::cout << std::format("{:.1f}%\n", 100.0 * sevens / throws);
    return 0;
}
