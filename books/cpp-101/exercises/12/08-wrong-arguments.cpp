// Chapter 12 example: calling a function with too few arguments. This
// file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o wrong-arguments exercises/12/08-wrong-arguments.cpp
// Run:     (does not compile)

#include <iostream>

double area(double width, double height) {
    return width * height;
}

int main() {
    std::cout << area(4.5) << "\n";
    return 0;
}
