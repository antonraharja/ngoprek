// Chapter 11 example: counting, summing, finding the largest, and
// searching.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o patterns exercises/11/01-patterns.cpp
// Run:     ./patterns

#include <iostream>
#include <string>

int main() {
    std::string digits = "4092716";

    int count = 0;
    int sum = 0;
    char largest = digits[0];
    bool has_seven = false;

    for (char digit : digits) {
        ++count;
        sum += digit - '0';
        if (digit > largest) {
            largest = digit;
        }
        if (digit == '7') {
            has_seven = true;
        }
    }

    std::cout << count << " digits, sum " << sum << ", largest " << largest << "\n";
    std::cout << std::boolalpha << "has a 7: " << has_seven << "\n";
    return 0;
}
