// Chapter 11 example: homework 3, wrong attempt: is_prime created
// before the outer loop.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o primes-flag-outside exercises/11/15-primes-flag-outside.cpp
// Run:     ./primes-flag-outside

#include <iostream>

int main() {
    bool is_prime = true;
    for (int number = 2; number <= 50; ++number) {
        for (int divisor = 2; divisor * divisor <= number; ++divisor) {
            if (number % divisor == 0) {
                is_prime = false;
                break;
            }
        }
        if (is_prime) {
            std::cout << number << " ";
        }
    }
    std::cout << "\n";
    return 0;
}
