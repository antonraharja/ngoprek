// Homework 04, problem 3: Wrong output. It compiles without a
// warning, but the last line is wrong.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o wrong-output exercises/04/homework/03-wrong-output.cpp
// Run:     ./wrong-output

#include <iostream>

int main() {
    std::cout << "Apples: 4\n";
    std::cout << "Pears: 5\n";
    // This line should print "Total: 9".
    std::cout << "Total: " << 4 << 5 << "\n";
    return 0;
}
