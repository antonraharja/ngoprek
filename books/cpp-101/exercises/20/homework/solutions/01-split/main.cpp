// Homework 20, problem 1 -- solution: Split it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o split main.cpp text.cpp
// Run:     ./split

#include "text.h"

#include <iostream>

int main() {
    std::cout << framed("Split me");
    return 0;
}
