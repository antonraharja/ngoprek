// Chapter 19 example: dates with the members in the wrong order.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o date-day-first exercises/19/10-date-day-first.cpp
// Run:     ./date-day-first

#include <algorithm>
#include <compare>
#include <format>
#include <iostream>
#include <vector>

struct Date {
    int day = 1;  // wrong: the day decides first
    int month = 1;
    int year = 0;

    auto operator<=>(const Date&) const = default;
};

int main() {
    std::vector<Date> dates = {{2, 11, 2026}, {31, 12, 2025}, {9, 3, 2026}};
    std::ranges::sort(dates);
    for (const Date& date : dates) {
        std::cout << std::format("{:04}-{:02}-{:02}\n", date.year, date.month, date.day);
    }
    return 0;
}
