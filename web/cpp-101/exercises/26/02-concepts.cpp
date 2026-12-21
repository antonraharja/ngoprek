// Chapter 26 example: saying what a type must be able to do.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o concepts exercises/26/02-concepts.cpp
// Run:     ./concepts

#include <concepts>
#include <iostream>
#include <vector>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (const T& value : values) {
        total += value;
    }
    return total;
}

int main() {
    std::cout << sum(std::vector<int>{1, 2, 3}) << "\n";
    std::cout << sum(std::vector<double>{1.5, 2.25}) << "\n";
    return 0;
}
