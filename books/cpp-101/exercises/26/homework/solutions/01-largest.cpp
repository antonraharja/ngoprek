// Homework 26, problem 1 -- solution: Largest.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o largest exercises/26/homework/solutions/01-largest.cpp
// Run:     ./largest

#include <iostream>
#include <string>
#include <vector>

template <typename T>
T largest(const std::vector<T>& values) {
    T best = values.at(0);
    for (const T& value : values) {
        if (value > best) {
            best = value;
        }
    }
    return best;
}

int main() {
    std::cout << largest(std::vector<int>{4, 9, 2}) << "\n";
    std::cout << largest(std::vector<double>{1.5, 0.5}) << "\n";
    std::cout << largest(std::vector<std::string>{"pear", "apple", "plum"}) << "\n";
    return 0;
}
