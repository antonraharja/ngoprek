// Homework 27, problem 2 -- solution: Age, a wrong attempt: the
// conversion happens in the middle of the output.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o age-wrong exercises/27/homework/solutions/02-age-wrong.cpp
// Run:     ./age-wrong

#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    std::string text;
    std::cout << "Age: ";
    std::getline(std::cin, text);
    try {
        std::cout << "Next year: " << std::stoi(text) + 1 << "\n";
    } catch (const std::invalid_argument&) {
        std::cout << "That is not a number.\n";
    }
    return 0;
}
