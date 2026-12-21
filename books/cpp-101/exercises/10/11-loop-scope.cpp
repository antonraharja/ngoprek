// Chapter 10 example: the loop variable does not exist after the
// loop. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o loop-scope exercises/10/11-loop-scope.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    for (int i = 0; i < 5; ++i) {
        std::cout << i << " ";
    }
    std::cout << "\nlast was " << i << "\n";
    return 0;
}
