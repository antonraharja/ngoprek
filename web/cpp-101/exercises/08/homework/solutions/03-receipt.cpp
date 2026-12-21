// Homework 08, problem 3 -- solution: Receipt.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o receipt exercises/08/homework/solutions/03-receipt.cpp
// Run:     ./receipt

#include <format>
#include <iostream>
#include <string>

int main() {
    // Prices in cents, as Chapter 6 recommends for money.
    int noodle_price = 1250;
    int tea_price = 850;
    int noodle_count = 2;
    int tea_count = 1;

    int noodles = noodle_count * noodle_price;
    int tea = tea_count * tea_price;
    int total = noodles + tea;

    std::string noodles_label = std::format("Noodles x{}", noodle_count);
    std::string tea_label = std::format("Iced tea x{}", tea_count);

    std::string noodles_amount = std::format("{}.{:02}", noodles / 100, noodles % 100);
    std::string tea_amount = std::format("{}.{:02}", tea / 100, tea % 100);
    std::string total_amount = std::format("{}.{:02}", total / 100, total % 100);

    std::cout << std::format("{:<12}{:>10}\n", noodles_label, noodles_amount);
    std::cout << std::format("{:<12}{:>10}\n", tea_label, tea_amount);
    std::cout << std::format("{:-<22}\n", "");
    std::cout << std::format("{:<12}{:>10}\n", "Total", total_amount);
    return 0;
}
