// Chapter 27 example: std::stoi accepts more than a whole number.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o stoi exercises/27/06-stoi.cpp
// Run:     ./stoi

#include <iostream>
#include <string>

int main() {
    std::cout << std::stoi("12abc") << "\n";
    std::cout << std::stoi("  7") << "\n";
    std::cout << std::stoi("3.9") << "\n";
    return 0;
}
