// Chapter 17 example: arithmetic on an enum class. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o enum-arithmetic exercises/17/14-enum-arithmetic.cpp
// Run:     (does not compile)

enum class Day { monday, tuesday, wednesday, thursday, friday, saturday, sunday };

Day next_day(Day day) {
    return day + 1;
}

int main() {
    Day day = next_day(Day::monday);
    return static_cast<int>(day);
}
