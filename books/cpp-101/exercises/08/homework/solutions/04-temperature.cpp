// Homework 08, problem 4 -- solution: Temperature.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o temperature exercises/08/homework/solutions/04-temperature.cpp
// Run:     ./temperature

#include <format>
#include <iostream>

int main() {
    double celsius = 0;
    std::cout << "Celsius: ";
    std::cin >> celsius;

    double fahrenheit = celsius * 9 / 5 + 32;
    double kelvin = celsius + 273.15;

    std::cout << std::format("{:<12}{:>8.1f}\n", "Celsius", celsius);
    std::cout << std::format("{:<12}{:>8.1f}\n", "Fahrenheit", fahrenheit);
    std::cout << std::format("{:<12}{:>8.1f}\n", "Kelvin", kelvin);
    return 0;
}
