// Homework 03, problem 2 -- solution: Print a quote, a wrong attempt:
// only the first quote is escaped. This file does not compile, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o quote-wrong exercises/03/homework/solutions/02-quote-wrong.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    std::cout << "\"Slow is smooth," said Arif.\n";
    return 0;
}
