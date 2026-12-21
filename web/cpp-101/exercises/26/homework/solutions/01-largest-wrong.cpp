// Homework 26, problem 1 -- solution: Largest, a wrong attempt: bare
// braces give no type. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o largest-wrong exercises/26/homework/solutions/01-largest-wrong.cpp
// Run:     (does not compile)

#include <iostream>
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
    std::cout << largest({4, 9, 2}) << "\n";
    return 0;
}
