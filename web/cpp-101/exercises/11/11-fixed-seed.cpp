// Chapter 11 example: a fixed seed gives the same numbers on every
// run.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o fixed-seed exercises/11/11-fixed-seed.cpp
// Run:     ./fixed-seed

#include <iostream>
#include <random>

int main() {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> die(1, 6);

    for (int i = 0; i < 10; ++i) {
        std::cout << die(generator) << " ";
    }
    std::cout << "\n";
    return 0;
}
