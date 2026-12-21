// Chapter 04 example: one missing quote, four messages. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-open-quote exercises/04/05-missing-open-quote.cpp
// Run:     ./missing-open-quote

#include <iostream>

int main() {
    std::cout << Ready.\n";
    return 0;
}
