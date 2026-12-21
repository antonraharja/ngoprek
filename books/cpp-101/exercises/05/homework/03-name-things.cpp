// Homework 05, problem 3: Name things. The program works. Make it
// readable.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o name-things exercises/05/homework/03-name-things.cpp
// Run:     ./name-things

#include <iostream>

int main() {
    int a = 25;
    int b = 4;
    int c = a * b;
    std::cout << c << "\n";
    c = c - 10;
    std::cout << c << "\n";
    return 0;
}
