// Chapter 08 example: reading a word and a number.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cin exercises/08/01-cin.cpp
// Run:     ./cin

#include <iostream>
#include <string>

int main() {
    std::string name;
    int age = 0;

    std::cout << "Name: ";
    std::cin >> name;
    std::cout << "Age: ";
    std::cin >> age;

    std::cout << name << " will be " << age + 1 << " next year.\n";
    return 0;
}
