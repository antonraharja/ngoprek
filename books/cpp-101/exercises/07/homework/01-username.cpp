// Homework 07, problem 1: Username. Build a username from a name and
// a year.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o username exercises/07/homework/01-username.cpp
// Run:     ./username

#include <iostream>
#include <string>

int main() {
    std::string first = "budi";
    std::string last = "santoso";
    int year = 2009;

    // TODO: first letter of first, then last, then the last two digits
    // of year. For these values: bsantoso09
    std::cout << first << last << year << "\n";
    return 0;
}
