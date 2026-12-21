// Homework 17, problem 2 -- solution: Weekday.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o weekday exercises/17/homework/solutions/02-weekday.cpp
// Run:     ./weekday

#include <iostream>

enum class Day { monday, tuesday, wednesday, thursday, friday, saturday, sunday };

bool is_weekend(Day day) {
    return day == Day::saturday || day == Day::sunday;
}

Day next_day(Day day) {
    constexpr int days_per_week = 7;
    return static_cast<Day>((static_cast<int>(day) + 1) % days_per_week);
}

int main() {
    std::cout << std::boolalpha;
    std::cout << "friday: " << is_weekend(Day::friday) << "\n";
    std::cout << "after friday: " << is_weekend(next_day(Day::friday)) << "\n";
    std::cout << "sunday, then monday: " << (next_day(Day::sunday) == Day::monday) << "\n";
    return 0;
}
