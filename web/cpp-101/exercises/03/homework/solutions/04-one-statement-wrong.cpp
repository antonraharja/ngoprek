// Homework 03, problem 4 -- solution: One statement, a wrong attempt:
// a semicolon on every line. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o one-statement-wrong exercises/03/homework/solutions/04-one-statement-wrong.cpp
// Run:     ./one-statement-wrong

#include <iostream>

int main() {
    std::cout << "   /\\\n";
              << "  /  \\\n";
              << "  |  |\n";
              << "  |__|\n";
              << "  /\\/\\\n";
    return 0;
}
