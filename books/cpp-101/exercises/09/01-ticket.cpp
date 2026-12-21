// Chapter 09 example: if, else if and else.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o ticket exercises/09/01-ticket.cpp
// Run:     ./ticket

#include <iostream>

int main() {
    int age = 0;
    std::cout << "Age: ";
    std::cin >> age;

    if (age < 0) {
        std::cout << "That is not an age.\n";
    } else if (age < 12) {
        std::cout << "Child ticket: 20000\n";
    } else {
        std::cout << "Adult ticket: 40000\n";
    }
    return 0;
}
