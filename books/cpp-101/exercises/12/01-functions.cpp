// Chapter 12 example: defining and calling functions.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o functions exercises/12/01-functions.cpp
// Run:     ./functions

#include <format>
#include <iostream>
#include <string>

double area(double width, double height) {
    return width * height;
}

std::string greeting(const std::string& name) {
    return "Hello, " + name;
}

void print_line(int length) {
    for (int i = 0; i < length; ++i) {
        std::cout << "-";
    }
    std::cout << "\n";
}

int main() {
    std::cout << greeting("Keiko") << "\n";
    print_line(12);
    double room = area(4.5, 3);
    std::cout << std::format("The room is {} square metres\n", room);
    return 0;
}
