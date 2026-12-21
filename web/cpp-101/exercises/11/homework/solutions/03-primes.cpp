// Homework 11, problem 3 -- solution: Primes.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o primes exercises/11/homework/solutions/03-primes.cpp
// Run:     ./primes

#include <iostream>

int main() {
    for (int number = 2; number <= 50; ++number) {
        bool is_prime = true;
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
