// Homework 06, problem 1 -- solution: Minutes.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o minutes exercises/06/homework/solutions/01-minutes.cpp
// Run:     ./minutes

#include <iostream>

int main() {
    constexpr int minutes_per_hour = 60;
    int total_minutes = 135;

    int hours = total_minutes / minutes_per_hour;
    int minutes = total_minutes % minutes_per_hour;

    std::cout << hours << " h " << minutes << " min\n";
    return 0;
}
