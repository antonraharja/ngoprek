// Homework 14, problem 3: No duplicates.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-duplicates exercises/14/homework/03-no-duplicates.cpp
// Run:     ./no-duplicates

#include <iostream>
#include <vector>

// TODO: write contains and without_duplicates.

int main() {
    std::vector<int> numbers = {4, 7, 4, 1, 7, 7, 9};
    // TODO: print 4 7 1 9
    std::cout << numbers.size() << "\n";
    return 0;
}
