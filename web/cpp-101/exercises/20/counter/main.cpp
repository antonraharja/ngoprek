// Chapter 20 example: using a class from another file.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o counter main.cpp counter.cpp
// Run:     ./counter

#include "counter.h"

#include <iostream>

int main() {
    WordCounter counter;
    counter.add("cat");
    counter.add("dog");
    counter.add("cat");
    std::cout << counter.count("cat") << " " << counter.count("bird") << "\n";
    return 0;
}
