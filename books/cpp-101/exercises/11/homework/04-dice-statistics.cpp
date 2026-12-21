// Homework 11, problem 4: Dice statistics. How often is the sum of
// two dice 7?
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dice-statistics exercises/11/homework/04-dice-statistics.cpp
// Run:     ./dice-statistics

#include <format>
#include <iostream>
#include <random>

int main() {
    std::random_device device;
    std::mt19937 generator(device());
    std::uniform_int_distribution<int> die(1, 6);

    // TODO: throw two dice 100000 times and print the percentage of
    // throws with sum 7, with one decimal.
    std::cout << die(generator) + die(generator) << "\n";
    return 0;
}
