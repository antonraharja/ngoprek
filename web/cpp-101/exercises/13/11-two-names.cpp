// Chapter 13 example: a reference cannot be moved to another
// variable.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o two-names exercises/13/11-two-names.cpp
// Run:     ./two-names

#include <iostream>

int main() {
    int keiko = 10;
    int arif = 20;
    int& player = keiko;

    player = arif;
    player += 1;

    std::cout << "keiko " << keiko << ", arif " << arif << "\n";
    return 0;
}
