// Homework 13, problem 3 -- solution: Put in order. A wrong attempt
// with copies.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o order-copies exercises/13/homework/solutions/03-order-copies.cpp
// Run:     ./order-copies

#include <iostream>
#include <utility>

void order(int a, int b) {
    if (a > b) {
        std::swap(a, b);
    }
}

int main() {
    int low = 9;
    int high = 4;
    order(low, high);
    std::cout << low << " " << high << "\n";
    return 0;
}
