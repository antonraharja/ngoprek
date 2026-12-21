// Homework 19, problem 1 -- solution: Money.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o money exercises/19/homework/solutions/01-money.cpp
// Run:     ./money

#include <format>
#include <iostream>

struct Money {
    long long cents = 0;
};

Money operator+(Money a, Money b) {
    return {a.cents + b.cents};
}

Money operator*(Money money, int count) {
    return {money.cents * count};
}

std::ostream& operator<<(std::ostream& out, Money money) {
    return out << std::format("{}.{:02}", money.cents / 100, money.cents % 100);
}

int main() {
    Money price{1250};
    Money delivery{305};
    std::cout << price << "\n";
    std::cout << price * 3 + delivery << "\n";
    return 0;
}
