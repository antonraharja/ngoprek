// Chapter 13 example: a swap with copies does nothing; a swap with
// references works.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o swap exercises/13/05-swap.cpp
// Run:     ./swap

#include <iostream>

void swap_copies(int a, int b) {
    int old_a = a;
    a = b;
    b = old_a;
}

void swap_values(int& a, int& b) {
    int old_a = a;
    a = b;
    b = old_a;
}

int main() {
    int left = 1;
    int right = 2;
    swap_copies(left, right);
    std::cout << "after swap_copies: " << left << " " << right << "\n";
    swap_values(left, right);
    std::cout << "after swap_values: " << left << " " << right << "\n";
    return 0;
}
