// Homework 05, problem 2 -- solution: Swap.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o swap exercises/05/homework/solutions/02-swap.cpp
// Run:     ./swap

#include <iostream>
#include <string>

int main() {
    std::string left = "tea";
    std::string right = "coffee";

    std::string saved = left;
    left = right;
    right = saved;

    std::cout << "left: " << left << ", right: " << right << "\n";
    return 0;
}
