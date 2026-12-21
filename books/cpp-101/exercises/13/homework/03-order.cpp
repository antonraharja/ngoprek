// Homework 13, problem 3: Put in order.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o order exercises/13/homework/03-order.cpp
// Run:     ./order

#include <iostream>
#include <utility>

// TODO: write order(a, b), which swaps the two variables of the
// caller if the first is larger than the second.

int main() {
    int low = 9;
    int high = 4;
    // TODO: call order(low, high);
    std::cout << low << " " << high << "\n";  // should print 4 9
    return 0;
}
