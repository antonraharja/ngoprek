// Homework 05, problem 1 -- solution: Pick the type.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o pick-the-type exercises/05/homework/solutions/01-pick-the-type.cpp
// Run:     ./pick-the-type

#include <iostream>
#include <string>

int main() {
    std::string city = "Bandung";
    double temperature = 31.5;
    int student_count = 32;
    bool is_raining = false;
    char seat = 'C';

    std::cout << std::boolalpha;
    std::cout << "City: " << city << "\n";
    std::cout << "Temperature: " << temperature << "\n";
    std::cout << "Students: " << student_count << "\n";
    std::cout << "Raining: " << is_raining << "\n";
    std::cout << "Seat: " << seat << "\n";
    return 0;
}
