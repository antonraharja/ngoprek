// Chapter 10 example: homework 3: the balance after each of the first
// months.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o savings-trace exercises/10/14-savings-trace.cpp
// Run:     ./savings-trace

#include <format>
#include <iostream>

int main() {
    constexpr double deposit = 150'000;
    constexpr double monthly_rate = 0.01;

    double balance = 500'000;
    for (int month = 1; month <= 4; ++month) {
        double growth = balance * monthly_rate;
        balance += growth;
        balance += deposit;
        std::cout << std::format("month {}: +{:.0f} growth, balance {:.0f}\n",
                                 month, growth, balance);
    }
    return 0;
}
