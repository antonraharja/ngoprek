// Chapter 03 example: std::endl and \n give the same output.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o endl exercises/03/08-endl.cpp
// Run:     ./endl

#include <iostream>

int main() {
    std::cout << "With a newline character\n";
    std::cout << "With std::endl" << std::endl;
    return 0;
}
