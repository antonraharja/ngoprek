// Chapter 07 example: "Level " + 5 compiles, but does not add a
// number to the text, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o text-plus-number exercises/07/05-text-plus-number.cpp
// Run:     ./text-plus-number

#include <iostream>
#include <string>

int main() {
    std::cout << "[" << "Level " + 5 << "]\n";
    std::cout << "[" << "Level " + std::to_string(5) << "]\n";

    std::string label = "Level ";
    label += std::to_string(5);
    std::cout << "[" << label << "]\n";
    return 0;
}
