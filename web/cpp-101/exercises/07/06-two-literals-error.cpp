// Chapter 07 example: + between two pieces of quoted text. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o two-literals-error exercises/07/06-two-literals-error.cpp
// Run:     ./two-literals-error

#include <iostream>
#include <string>

int main() {
    std::string greeting = "Hello, " + "Keiko";
    std::cout << greeting << "\n";
    return 0;
}
