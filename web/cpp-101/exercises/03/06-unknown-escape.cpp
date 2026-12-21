// Chapter 03 example: a backslash that is not doubled. It compiles,
// with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o unknown-escape exercises/03/06-unknown-escape.cpp
// Run:     ./unknown-escape

#include <iostream>

int main() {
    std::cout << "C:\Games\new\n";
    return 0;
}
