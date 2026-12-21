// Homework 27, problem 2: Age.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o age exercises/27/homework/02-age.cpp
// Run:     ./age

#include <iostream>
#include <string>

int main() {
    std::string text;
    std::cout << "Age: ";
    std::getline(std::cin, text);
    // TODO: std::stoi throws when the text is not a number. Catch it.
    std::cout << "Next year: " << std::stoi(text) + 1 << "\n";
    return 0;
}
