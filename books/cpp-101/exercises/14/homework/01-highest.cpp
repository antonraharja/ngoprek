// Homework 14, problem 1: Highest and lowest.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o highest exercises/14/homework/01-highest.cpp
// Run:     ./highest

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {72, 95, 58, 88, 61};
    // TODO: print the highest and the lowest score.
    std::cout << scores.size() << " scores\n";
    return 0;
}
