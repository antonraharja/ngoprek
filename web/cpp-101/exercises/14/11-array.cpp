// Chapter 14 example: std::array has a fixed size that is part of its
// type.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o array exercises/14/11-array.cpp
// Run:     ./array

#include <array>
#include <iostream>

int main() {
    std::array<int, 12> days = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total = 0;
    for (int count : days) {
        total += count;
    }
    std::cout << days.size() << " months, " << total << " days\n";

    std::array<int, 5> scores{};
    scores[0] = 70;
    for (int score : scores) {
        std::cout << score << " ";
    }
    std::cout << "\n";
    return 0;
}
