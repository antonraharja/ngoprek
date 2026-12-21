// Chapter 07 example: converting between numbers and strings.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o numbers-and-text exercises/07/03-numbers-and-text.cpp
// Run:     ./numbers-and-text

#include <iostream>
#include <string>

int main() {
    std::string typed = "42";
    std::cout << typed + typed << "\n";

    int number = std::stoi(typed);
    std::cout << number + number << "\n";

    double price = std::stod("12.75");
    std::cout << price * 2 << "\n";

    std::string label = "Level " + std::to_string(number);
    std::cout << label << "\n";
    return 0;
}
