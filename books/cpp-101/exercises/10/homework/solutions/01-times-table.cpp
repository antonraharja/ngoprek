// Homework 10, problem 1 -- solution: Times table.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o times-table exercises/10/homework/solutions/01-times-table.cpp
// Run:     ./times-table

#include <iostream>

int main() {
    constexpr int table = 7;
    for (int i = 1; i <= 10; ++i) {
        std::cout << table << " x " << i << " = " << table * i << "\n";
    }
    return 0;
}
