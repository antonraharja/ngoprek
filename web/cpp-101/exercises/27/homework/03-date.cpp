// Homework 27, problem 3: Valid dates only.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o date exercises/27/homework/03-date.cpp
// Run:     ./date

#include <iostream>

// TODO: turn this into a class that cannot hold an invalid date.
struct Date {
    int year = 0;
    int month = 0;
    int day = 0;
};

int main() {
    Date date{2026, 2, 31};
    std::cout << date.year << "-" << date.month << "-" << date.day << "\n";
    return 0;
}
