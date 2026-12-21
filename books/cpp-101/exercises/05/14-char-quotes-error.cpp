// Chapter 05 example: double quotes for a char. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o char-quotes-error exercises/05/14-char-quotes-error.cpp
// Run:     ./char-quotes-error

#include <iostream>

int main() {
    char seat = "C";
    std::cout << seat << "\n";
    return 0;
}
