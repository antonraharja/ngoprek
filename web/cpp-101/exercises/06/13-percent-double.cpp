// Chapter 06 example: changing the type of the result does not fix
// integer division, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o percent-double exercises/06/13-percent-double.cpp
// Run:     ./percent-double

#include <iostream>

int main() {
    int correct = 17;
    int questions = 20;

    double percent = correct / questions * 100;

    std::cout << percent << "%\n";
    return 0;
}
