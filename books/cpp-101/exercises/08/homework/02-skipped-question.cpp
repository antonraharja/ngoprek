// Homework 08, problem 2: Skipped question. The program does not wait
// for the city.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o skipped-question exercises/08/homework/02-skipped-question.cpp
// Run:     ./skipped-question

#include <iostream>
#include <string>

int main() {
    int age = 0;
    std::string city;

    std::cout << "Age: ";
    std::cin >> age;
    std::cout << "City: ";
    std::getline(std::cin, city);

    std::cout << age << ", from " << city << "\n";
    return 0;
}
