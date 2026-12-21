// Chapter 05 example: reading a variable that has no starting value.
// It compiles with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o uninitialised exercises/05/09-uninitialised.cpp
// Run:     ./uninitialised

#include <iostream>

int main() {
    int score;
    std::cout << score << "\n";
    return 0;
}
