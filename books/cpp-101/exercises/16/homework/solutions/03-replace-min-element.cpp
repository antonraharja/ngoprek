// Homework 16, problem 3 -- solution: Replace the loops. A wrong
// attempt that stores an iterator in an int. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o replace-min-element exercises/16/homework/solutions/03-replace-min-element.cpp
// Run:     ./replace-min-element

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> ages = {15, 12, 18, 21, 9};
    int youngest = std::ranges::min_element(ages);
    std::cout << youngest << "\n";
    return 0;
}
