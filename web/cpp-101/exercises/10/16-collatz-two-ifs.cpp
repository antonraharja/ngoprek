// Chapter 10 example: homework 4, wrong attempt: two ifs. Stopped
// after 15 steps, because it never ends.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o collatz-two-ifs exercises/10/16-collatz-two-ifs.cpp
// Run:     ./collatz-two-ifs

#include <iostream>

int main() {
    int number = 6;
    int steps = 0;

    while (number != 1 && steps < 15) {
        if (number % 2 == 0) {
            number /= 2;
        }
        if (number % 2 != 0) {
            number = 3 * number + 1;
        }
        std::cout << number << " ";
        ++steps;
    }
    std::cout << "\nstopped after " << steps << " steps\n";
    return 0;
}
