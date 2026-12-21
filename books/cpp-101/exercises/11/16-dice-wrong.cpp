// Chapter 11 example: homework 4, wrong attempts: one die from 2 to
// 12, and an integer percentage.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dice-wrong exercises/11/16-dice-wrong.cpp
// Run:     ./dice-wrong

#include <iostream>
#include <random>

int main() {
    constexpr int throws = 100'000;

    std::random_device device;
    std::mt19937 generator(device());
    std::uniform_int_distribution<int> two_to_twelve(2, 12);

    int sevens = 0;
    for (int i = 0; i < throws; ++i) {
        if (two_to_twelve(generator) == 7) {
            ++sevens;
        }
    }
    std::cout << "one die from 2 to 12: " << 100 * sevens / throws << "%\n";
    return 0;
}
