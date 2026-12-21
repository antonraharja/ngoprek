// Chapter 09 example: && skips its right side when the left side is
// false.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o short-circuit exercises/09/09-short-circuit.cpp
// Run:     ./short-circuit

#include <iostream>

int main() {
    int total = 0;
    int count = 0;
    std::cout << "Total and count: ";
    std::cin >> total >> count;

    if (count != 0 && total / count > 5) {
        std::cout << "The average is above 5.\n";
    } else if (count == 0) {
        std::cout << "No items, so no average.\n";
    } else {
        std::cout << "The average is 5 or less.\n";
    }
    return 0;
}
