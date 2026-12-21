// Chapter 11 example: the generator created inside the loop. Every
// throw is the same.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o generator-in-loop exercises/11/12-generator-in-loop.cpp
// Run:     ./generator-in-loop

#include <iostream>
#include <random>

int main() {
    for (int i = 0; i < 10; ++i) {
        std::mt19937 generator(42);
        std::uniform_int_distribution<int> die(1, 6);
        std::cout << die(generator) << " ";
    }
    std::cout << "\n";
    return 0;
}
