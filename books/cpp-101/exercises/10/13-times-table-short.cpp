// Chapter 10 example: homework 1, wrong attempt: i < 10.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o times-table-short exercises/10/13-times-table-short.cpp
// Run:     ./times-table-short

#include <iostream>

int main() {
    constexpr int table = 7;
    for (int i = 1; i < 10; ++i) {
        std::cout << table << " x " << i << " = " << table * i << "\n";
    }
    return 0;
}
