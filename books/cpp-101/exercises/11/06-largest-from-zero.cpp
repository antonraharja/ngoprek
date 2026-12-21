// Chapter 11 example: the largest pattern started at 0. Wrong when
// every number is negative.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o largest-from-zero exercises/11/06-largest-from-zero.cpp
// Run:     ./largest-from-zero

#include <iostream>

int main() {
    int largest = 0;
    int number = 0;

    std::cout << "Numbers, then Ctrl+D:\n";
    while (std::cin >> number) {
        if (number > largest) {
            largest = number;
        }
    }
    std::cout << "Largest: " << largest << "\n";
    return 0;
}
