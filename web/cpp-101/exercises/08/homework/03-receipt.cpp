// Homework 08, problem 3: Receipt. Line up the columns with
// std::format.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o receipt exercises/08/homework/03-receipt.cpp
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

    // TODO: calculate the amounts and print the receipt from the book.
    std::cout << std::format("TODO: {} x {} and {} x {} cents\n",
                             noodle_count, noodle_price, tea_count, tea_price);
    return 0;
}
