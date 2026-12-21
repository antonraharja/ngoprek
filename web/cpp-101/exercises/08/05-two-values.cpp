// Chapter 08 example: one >> after another reads several values, on
// one line or on several.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o two-values exercises/08/05-two-values.cpp
// Run:     ./two-values

#include <iostream>

int main() {
    int width = 0;
    int height = 0;

    std::cout << "Width and height: ";
    std::cin >> width >> height;

    std::cout << "Area: " << width * height << "\n";
    return 0;
}
