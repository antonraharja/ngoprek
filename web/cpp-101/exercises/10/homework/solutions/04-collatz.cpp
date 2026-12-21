// Homework 10, problem 4 -- solution: Collatz.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o collatz exercises/10/homework/solutions/04-collatz.cpp
// Run:     ./collatz

#include <iostream>
#include <string>

int main() {
    int number = 0;
    std::cout << "Start: ";
    std::cin >> number;

    if (number < 1) {
        std::cout << "Please start with 1 or more.\n";
        return 1;
    }

    int steps = 0;
    int highest = number;
    while (number != 1) {
        std::cout << number << " ";
        if (number % 2 == 0) {
            number /= 2;
        } else {
            number = 3 * number + 1;
        }
        if (number > highest) {
            highest = number;
        }
        ++steps;
    }
    std::cout << "1\n";
    std::string unit = steps == 1 ? "step" : "steps";
    std::cout << steps << " " << unit << ", highest " << highest << "\n";
    return 0;
}
