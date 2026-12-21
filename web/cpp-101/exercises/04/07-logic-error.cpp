// Chapter 04 example: it compiles without a warning, and the answer
// is wrong.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o logic-error exercises/04/07-logic-error.cpp
// Run:     ./logic-error

#include <iostream>

int main() {
    // A minute has 60 seconds.
    std::cout << "Seconds in 3 minutes: " << 3 + 60 << "\n";
    return 0;
}
