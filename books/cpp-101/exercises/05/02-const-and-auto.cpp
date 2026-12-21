// Chapter 05 example: const, constexpr and auto.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-and-auto exercises/05/02-const-and-auto.cpp
// Run:     ./const-and-auto

#include <iostream>
#include <string>

int main() {
    constexpr int seconds_per_minute = 60;
    const std::string title = "Space Run";
    auto minutes = 3;
    auto price = 2.5;

    std::cout << title << "\n";
    std::cout << minutes * seconds_per_minute << " seconds\n";
    std::cout << "price " << price << "\n";
    return 0;
}
