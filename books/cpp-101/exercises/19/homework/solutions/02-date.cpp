// Homework 19, problem 2 -- solution: Dates in order.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o date exercises/19/homework/solutions/02-date.cpp
// Run:     ./date

#include <algorithm>
#include <compare>
#include <format>
#include <iostream>
#include <vector>

struct Date {
    int year = 0;
    int month = 1;
    int day = 1;

    auto operator<=>(const Date&) const = default;
};

std::ostream& operator<<(std::ostream& out, const Date& date) {
    return out << std::format("{:04}-{:02}-{:02}", date.year, date.month, date.day);
}

int main() {
    std::vector<Date> dates = {{2026, 11, 2}, {2025, 12, 31}, {2026, 3, 9}};
    std::ranges::sort(dates);
    for (const Date& date : dates) {
        std::cout << date << "\n";
    }
    return 0;
}
