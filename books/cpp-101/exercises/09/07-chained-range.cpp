// Chapter 09 example: 0 <= x <= 10 does not check a range. It
// compiles with warnings, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o chained-range exercises/09/07-chained-range.cpp
// Run:     ./chained-range

#include <iostream>

int main() {
    int x = 50;

    if (0 <= x <= 10) {
        std::cout << x << " is from 0 to 10\n";
    } else {
        std::cout << x << " is outside 0 to 10\n";
    }
    return 0;
}
