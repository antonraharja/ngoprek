// Chapter 10 example: a semicolon after the for line. It compiles
// with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o stray-semicolon exercises/10/12-stray-semicolon.cpp
// Run:     ./stray-semicolon

#include <iostream>

int main() {
    int sum = 0;
    for (int i = 1; i <= 5; ++i);
    {
        sum += 1;
    }
    std::cout << "sum " << sum << "\n";
    return 0;
}
