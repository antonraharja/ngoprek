// Chapter 10 example: continue skips one round, break ends the loop.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o break-continue exercises/10/06-break-continue.cpp
// Run:     ./break-continue

#include <iostream>

int main() {
    for (int i = 1; i <= 20; ++i) {
        if (i % 3 == 0) {
            continue;
        }
        if (i > 10) {
            break;
        }
        std::cout << i << " ";
    }
    std::cout << "\n";
    return 0;
}
