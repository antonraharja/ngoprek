// Chapter 10 example: homework 3, wrong attempt: the deposit is added
// before the growth.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o savings-deposit-first exercises/10/15-savings-deposit-first.cpp
// Run:     ./savings-deposit-first

#include <format>
#include <iostream>

int main() {
    constexpr double goal = 2'000'000;
    constexpr double deposit = 150'000;
    constexpr double monthly_rate = 0.01;

    double balance = 500'000;
    int months = 0;
    while (balance < goal) {
        balance += deposit;
        balance += balance * monthly_rate;
        ++months;
    }
    std::cout << std::format("{} months, balance {:.0f}\n", months, balance);
    return 0;
}
