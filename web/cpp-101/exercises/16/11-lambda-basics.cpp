// Chapter 16 example: a lambda stored in a variable and called like a
// function.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o lambda-basics exercises/16/11-lambda-basics.cpp
// Run:     ./lambda-basics

#include <iostream>

int main() {
    auto square = [](int n) { return n * n; };
    auto greet = [](const char* name) { std::cout << "Hello, " << name << "\n"; };

    std::cout << square(7) << "\n";
    greet("Keiko");
    greet("Arif");
    return 0;
}
