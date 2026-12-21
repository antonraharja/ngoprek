// Chapter 25 example: override catches a misspelled name. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o override-typo exercises/25/05-override-typo.cpp
// Run:     (does not compile)

#include <iostream>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const { return 0; }
};

class Square : public Shape {
public:
    double aera() const override { return 4; }
};

int main() {
    Square square;
    std::cout << square.area() << "\n";
    return 0;
}
