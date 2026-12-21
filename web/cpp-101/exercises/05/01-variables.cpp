// Chapter 05 example: creating, printing and changing variables.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o variables exercises/05/01-variables.cpp
// Run:     ./variables

#include <iostream>
#include <string>

int main() {
    std::string player = "Keiko";
    int lives = 3;
    double speed = 4.5;
    bool has_key = false;
    char grade = 'A';

    std::cout << player << " has " << lives << " lives\n";
    std::cout << "speed " << speed << ", grade " << grade << "\n";
    std::cout << "has key: " << has_key << "\n";

    lives = lives - 1;
    has_key = true;
    std::cout << player << " has " << lives << " lives\n";
    std::cout << "has key: " << std::boolalpha << has_key << "\n";
    return 0;
}
