// Chapter 05 example: a swap that loses one of the values, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o wrong-swap exercises/05/15-wrong-swap.cpp
// Run:     ./wrong-swap

#include <iostream>
#include <string>

int main() {
    std::string left = "tea";
    std::string right = "coffee";

    left = right;
    right = left;

    std::cout << "left: " << left << ", right: " << right << "\n";
    return 0;
}
