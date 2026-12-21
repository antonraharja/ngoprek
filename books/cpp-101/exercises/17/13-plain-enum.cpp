// Chapter 17 example: the older enum without class.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o plain-enum exercises/17/13-plain-enum.cpp
// Run:     ./plain-enum

#include <iostream>

enum Color { red, green, blue };

int main() {
    Color color = green;
    int number = color + 10;  // converts to int by itself
    std::cout << number << "\n";

    int red_apples = red;  // the name red is visible everywhere
    std::cout << red_apples << "\n";
    return 0;
}
