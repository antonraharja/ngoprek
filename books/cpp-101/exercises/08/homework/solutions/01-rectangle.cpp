// Homework 08, problem 1 -- solution: Rectangle.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o rectangle exercises/08/homework/solutions/01-rectangle.cpp
// Run:     ./rectangle

#include <iostream>

int main() {
    double width = 0;
    double height = 0;

    std::cout << "Width: ";
    std::cin >> width;
    std::cout << "Height: ";
    std::cin >> height;

    std::cout << "Area: " << width * height << "\n";
    std::cout << "Perimeter: " << 2 * (width + height) << "\n";
    return 0;
}
