// Chapter 24 example: overflow of an int.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o overflow exercises/24/02-overflow.cpp
// Run:     ./overflow

#include <iostream>

int main() {
    int product = 1;
    for (int i = 1; i <= 13; ++i) {
        product *= i;
    }
    std::cout << product << "\n";
    return 0;
}
