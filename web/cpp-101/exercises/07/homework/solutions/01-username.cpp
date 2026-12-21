// Homework 07, problem 1 -- solution: Username.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o username exercises/07/homework/solutions/01-username.cpp
// Run:     ./username

#include <iostream>
#include <string>

int main() {
    std::string first = "budi";
    std::string last = "santoso";
    int year = 2009;

    std::string username = first.substr(0, 1) + last + std::to_string(year).substr(2);
    std::cout << username << "\n";
    return 0;
}
