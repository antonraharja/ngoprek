// Homework 04, problem 3 -- solution: Wrong output.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o wrong-output exercises/04/homework/solutions/03-wrong-output.cpp
// Run:     ./wrong-output

#include <iostream>

int main() {
    std::cout << "Apples: 4\n";
    std::cout << "Pears: 5\n";
    std::cout << "Total: " << 4 + 5 << "\n";
    return 0;
}
