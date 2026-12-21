// Chapter 20 example: a program in three files.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o temperature main.cpp temperature.cpp
// Run:     ./temperature

#include "temperature.h"

#include <iostream>

int main() {
    std::cout << temperature::to_fahrenheit(100) << "\n";
    std::cout << temperature::to_celsius(50) << "\n";
    return 0;
}
