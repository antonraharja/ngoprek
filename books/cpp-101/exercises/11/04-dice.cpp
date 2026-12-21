// Chapter 11 example: random numbers with <random>.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dice exercises/11/04-dice.cpp
// Run:     ./dice

#include <iostream>
#include <random>

int main() {
    std::random_device device;
    std::mt19937 generator(device());
    std::uniform_int_distribution<int> die(1, 6);

    for (int i = 0; i < 5; ++i) {
        std::cout << die(generator) << " ";
    }
    std::cout << "\n";
    return 0;
}
