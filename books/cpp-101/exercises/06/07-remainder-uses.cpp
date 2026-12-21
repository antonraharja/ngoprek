// Chapter 06 example: everyday uses of % and /.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o remainder-uses exercises/06/07-remainder-uses.cpp
// Run:     ./remainder-uses

#include <iostream>

int main() {
    int number = 17;
    std::cout << "17 % 2 = " << number % 2 << " (odd)\n";

    int year = 2024;
    std::cout << "last digit of 2024: " << year % 10 << "\n";
    std::cout << "without it: " << year / 10 << "\n";

    int seconds = 200;
    std::cout << seconds / 60 << " min " << seconds % 60 << " s\n";

    int hour = 22;
    int later = (hour + 5) % 24;
    std::cout << "5 hours after 22:00 is " << later << ":00\n";
    return 0;
}
