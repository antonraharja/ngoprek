// Homework 26, problem 1: Largest.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o largest exercises/26/homework/01-largest.cpp
// Run:     ./largest

#include <iostream>
#include <string>
#include <vector>

// TODO: turn this into a template that works for any type with >.
int largest(const std::vector<int>& values) {
    int best = values.at(0);
    for (int value : values) {
        if (value > best) {
            best = value;
        }
    }
    return best;
}

int main() {
    // Once largest is a template, write std::vector<int>{4, 9, 2} here:
    // a template cannot find T from bare braces.
    std::cout << largest({4, 9, 2}) << "\n";
    // TODO: try doubles and strings.
    return 0;
}
