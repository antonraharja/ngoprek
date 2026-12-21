// Chapter 25 example: an abstract class cannot be created. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o abstract-error exercises/25/04-abstract-error.cpp
// Run:     (does not compile)

#include <iostream>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
};

int main() {
    Shape shape;
    std::cout << shape.area() << "\n";
    return 0;
}
