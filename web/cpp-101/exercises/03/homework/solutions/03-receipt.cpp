// Homework 03, problem 3 -- solution: Receipt.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o receipt exercises/03/homework/solutions/03-receipt.cpp
// Run:     ./receipt

#include <iostream>

int main() {
    std::cout << "Noodles\t\t" << 12000 << "\n";
    std::cout << "Iced tea\t" << 8500 << "\n";
    std::cout << "Total\t\t" << 12000 + 8500 << "\n";
    return 0;
}
