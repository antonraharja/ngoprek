// Homework 09, problem 2 -- solution: Leap year.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o leap-year exercises/09/homework/solutions/02-leap-year.cpp
// Run:     ./leap-year

#include <iostream>

int main() {
    int year = 0;
    std::cout << "Year: ";
    std::cin >> year;

    bool leap = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);

    if (leap) {
        std::cout << year << " is a leap year\n";
    } else {
        std::cout << year << " is not a leap year\n";
    }
    return 0;
}
