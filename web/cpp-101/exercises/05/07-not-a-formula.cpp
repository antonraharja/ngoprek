// Chapter 05 example: an assignment copies a value once. It does not
// link two variables.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o not-a-formula exercises/05/07-not-a-formula.cpp
// Run:     ./not-a-formula

#include <iostream>

int main() {
    int price = 2000;
    int total = price * 3;
    std::cout << "total " << total << "\n";

    price = 5000;
    std::cout << "price " << price << ", total " << total << "\n";

    total = price * 3;
    std::cout << "total " << total << "\n";
    return 0;
}
