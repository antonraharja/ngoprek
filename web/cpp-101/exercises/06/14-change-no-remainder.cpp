// Chapter 06 example: the change problem without keeping the
// remainder, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o change-no-remainder exercises/06/14-change-no-remainder.cpp
// Run:     ./change-no-remainder

#include <iostream>

int main() {
    int change = 87500;

    std::cout << "50000: " << change / 50000 << "\n";
    std::cout << "20000: " << change / 20000 << "\n";
    std::cout << "10000: " << change / 10000 << "\n";
    return 0;
}
