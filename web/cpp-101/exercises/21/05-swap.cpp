// Chapter 21 example: changing the caller's variables through
// pointers and through references.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o swap exercises/21/05-swap.cpp
// Run:     ./swap

#include <iostream>

void swap_with_pointers(int* a, int* b) {
    int old_a = *a;
    *a = *b;
    *b = old_a;
}

void swap_with_references(int& a, int& b) {
    int old_a = a;
    a = b;
    b = old_a;
}

int main() {
    int left = 1;
    int right = 2;

    swap_with_pointers(&left, &right);
    std::cout << left << " " << right << "\n";

    swap_with_references(left, right);
    std::cout << left << " " << right << "\n";
    return 0;
}
