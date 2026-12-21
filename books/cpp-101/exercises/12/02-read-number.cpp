// Chapter 12 example: the input check from Chapter 10 as a function.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o read-number exercises/12/02-read-number.cpp
// Run:     ./read-number

#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

int read_number(const std::string& prompt, int lowest, int highest) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value && value >= lowest && value <= highest) {
            return value;
        }
        if (std::cin.eof()) {
            std::cout << "\nNo more input.\n";
            std::exit(1);
        }
        std::cout << "Please type a number from " << lowest << " to " << highest << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    int day = read_number("Day: ", 1, 31);
    int month = read_number("Month: ", 1, 12);
    std::cout << day << "/" << month << "\n";
    return 0;
}
