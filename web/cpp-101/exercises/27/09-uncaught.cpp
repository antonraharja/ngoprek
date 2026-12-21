// Chapter 27 example: an exception that nobody catches ends the
// program.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o uncaught exercises/27/09-uncaught.cpp
// Run:     ./uncaught

#include <iostream>
#include <stdexcept>

int main() {
    std::cout << "starting\n";
    throw std::runtime_error("cannot open settings.txt");
    std::cout << "never printed\n";
    return 0;
}
