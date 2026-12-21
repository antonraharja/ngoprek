// Homework 10, problem 3 -- solution: Savings.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o savings exercises/10/homework/solutions/03-savings.cpp
// Run:     ./savings

#include <format>
#include <iostream>

int main() {
    constexpr double goal = 2'000'000;
    constexpr double deposit = 150'000;
    constexpr double monthly_rate = 0.01;

    double balance = 500'000;
    int months = 0;
    while (balance < goal) {
        balance += balance * monthly_rate;
        balance += deposit;
        ++months;
    }
    std::cout << std::format("{} months, balance {:.0f}\n", months, balance);
    return 0;
}
