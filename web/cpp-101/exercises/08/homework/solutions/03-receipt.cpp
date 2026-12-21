// Homework 08, problem 3 -- solution: Receipt.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o receipt exercises/08/homework/solutions/03-receipt.cpp
// Run:     ./receipt

#include <format>
#include <iostream>

int main() {
    double noodles = 2 * 12.5;
    double tea = 8.5;

    std::cout << std::format("{:<12}{:>10.2f}\n", "Noodles x2", noodles);
    std::cout << std::format("{:<12}{:>10.2f}\n", "Iced tea x1", tea);
    std::cout << std::format("{:-<22}\n", "");
    std::cout << std::format("{:<12}{:>10.2f}\n", "Total", noodles + tea);
    return 0;
}
