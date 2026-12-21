// Chapter 08 example: the rectangle with int sizes, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o rectangle-int exercises/08/10-rectangle-int.cpp
// Run:     ./rectangle-int

#include <iostream>

int main() {
    int width = 0;
    int height = 0;

    std::cout << "Width: ";
    std::cin >> width;
    std::cout << "Height: ";
    std::cin >> height;

    std::cout << "Area: " << width * height << "\n";
    std::cout << "Perimeter: " << 2 * (width + height) << "\n";
    return 0;
}
