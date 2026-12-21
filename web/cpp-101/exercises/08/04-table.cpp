// Chapter 08 example: a table with aligned columns.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o table exercises/08/04-table.cpp
// Run:     ./table

#include <format>
#include <iostream>

int main() {
    std::cout << std::format("{:<10}{:>5}{:>10}\n", "Item", "Qty", "Price");
    std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Noodles", 3, 12.5);
    std::cout << std::format("{:<10}{:>5}{:>10.2f}\n", "Iced tea", 10, 8.0);
    return 0;
}
