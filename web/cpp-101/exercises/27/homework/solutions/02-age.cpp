// Homework 27, problem 2 -- solution: Age.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o age exercises/27/homework/solutions/02-age.cpp
// Run:     ./age

#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    std::string text;
    std::cout << "Age: ";
    std::getline(std::cin, text);
    try {
        int age = std::stoi(text);
        std::cout << "Next year: " << age + 1 << "\n";
    } catch (const std::invalid_argument&) {
        std::cout << "That is not a number.\n";
    } catch (const std::out_of_range&) {
        std::cout << "That number is too large.\n";
    }
    return 0;
}
