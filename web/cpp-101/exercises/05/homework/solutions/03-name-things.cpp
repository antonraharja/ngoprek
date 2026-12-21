// Homework 05, problem 3 -- solution: Name things.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o name-things exercises/05/homework/solutions/03-name-things.cpp
// Run:     ./name-things

#include <iostream>

int main() {
    constexpr int price_per_ticket = 25;
    constexpr int ticket_count = 4;
    constexpr int discount = 10;

    int total = price_per_ticket * ticket_count;
    std::cout << total << "\n";
    total = total - discount;
    std::cout << total << "\n";
    return 0;
}
