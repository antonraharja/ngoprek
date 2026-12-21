// Chapter 03 example: the value main returns becomes the exit code.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o exit-code exercises/03/04-exit-code.cpp
// Run:     ./exit-code

#include <iostream>

int main() {
    std::cout << "Something went wrong.\n";
    return 1;
}
