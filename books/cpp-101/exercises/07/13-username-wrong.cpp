// Chapter 07 example: two wrong ways to build the username, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o username-wrong exercises/07/13-username-wrong.cpp
// Run:     ./username-wrong

#include <iostream>
#include <string>

int main() {
    std::string first = "budi";
    std::string last = "santoso";
    int year = 2009;

    std::cout << first.substr(0, 1) + last + std::to_string(year % 100) << "\n";
    std::cout << first[0] + last[0] << "\n";
    return 0;
}
