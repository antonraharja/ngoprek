// Homework 06, problem 4 -- solution: Change.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o change exercises/06/homework/solutions/04-change.cpp
// Run:     ./change

#include <iostream>

int main() {
    int change = 87500;

    std::cout << "50000: " << change / 50000 << "\n";
    change %= 50000;
    std::cout << "20000: " << change / 20000 << "\n";
    change %= 20000;
    std::cout << "10000: " << change / 10000 << "\n";
    change %= 10000;
    std::cout << "5000: " << change / 5000 << "\n";
    change %= 5000;
    std::cout << "2000: " << change / 2000 << "\n";
    change %= 2000;
    std::cout << "1000: " << change / 1000 << "\n";
    change %= 1000;
    std::cout << "500: " << change / 500 << "\n";
    return 0;
}
