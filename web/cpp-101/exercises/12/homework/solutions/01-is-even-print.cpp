// Homework 12, problem 1 -- solution: Small functions. A wrong
// attempt that prints instead of returning. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o is-even-print exercises/12/homework/solutions/01-is-even-print.cpp
// Run:     (does not compile)

#include <iostream>

void is_even(int number) {
    std::cout << (number % 2 == 0) << "\n";
}

int main() {
    if (is_even(4)) {
        std::cout << "4 is even\n";
    }
    return 0;
}
