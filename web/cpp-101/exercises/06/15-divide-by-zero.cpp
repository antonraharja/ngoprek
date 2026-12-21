// Chapter 06 example: dividing by zero. A double gives inf; an int
// division by zero is undefined behaviour, and on Linux it stops the
// program.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o divide-by-zero exercises/06/15-divide-by-zero.cpp
// Run:     ./divide-by-zero

#include <iostream>

int main() {
    double cost = 120.0;
    double nobody = 0.0;
    std::cout << "120.0 / 0.0 = " << cost / nobody << "\n";

    int total = 120;
    int people = 0;
    int share = total / people;
    std::cout << "120 / 0 = " << share << "\n";
    return 0;
}
