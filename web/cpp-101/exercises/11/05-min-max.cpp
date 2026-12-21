// Chapter 11 example: count, sum, smallest and largest of numbers
// typed by the user.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o min-max exercises/11/05-min-max.cpp
// Run:     ./min-max

#include <format>
#include <iostream>

int main() {
    int count = 0;
    int sum = 0;
    int smallest = 0;
    int largest = 0;
    int number = 0;

    std::cout << "Numbers, then Ctrl+D:\n";
    while (std::cin >> number) {
        if (count == 0 || number < smallest) {
            smallest = number;
        }
        if (count == 0 || number > largest) {
            largest = number;
        }
        sum += number;
        ++count;
    }

    if (count == 0) {
        std::cout << "No numbers.\n";
        return 0;
    }
    double average = static_cast<double>(sum) / count;
    std::cout << std::format("{} numbers, sum {}, smallest {}, largest {}, average {:.2f}\n",
                             count, sum, smallest, largest, average);
    return 0;
}
