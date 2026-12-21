// Homework 27, problem 3 -- solution: Valid dates only.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o date exercises/27/homework/solutions/03-date.cpp
// Run:     ./date

#include <array>
#include <format>
#include <iostream>
#include <stdexcept>

bool is_leap(int year) {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

int days_in_month(int year, int month) {
    constexpr std::array<int, 12> days = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap(year)) {
        return 29;
    }
    return days.at(month - 1);
}

class Date {
public:
    Date(int year, int month, int day) : year_(year), month_(month), day_(day) {
        if (month < 1 || month > 12) {
            throw std::invalid_argument(std::format("there is no month {}", month));
        }
        if (day < 1 || day > days_in_month(year, month)) {
            throw std::invalid_argument(std::format("month {} has no day {}", month, day));
        }
    }

    void print() const { std::cout << std::format("{:04}-{:02}-{:02}\n", year_, month_, day_); }

private:
    int year_;
    int month_;
    int day_;
};

int main() {
    try {
        Date(2028, 2, 29).print();
        Date(2026, 2, 31).print();
    } catch (const std::invalid_argument& error) {
        std::cout << "error: " << error.what() << "\n";
    }
    return 0;
}
