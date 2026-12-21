// Chapter 25 example: std::variant, for a fixed list of types.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o variant exercises/25/03-variant.cpp
// Run:     ./variant

#include <iostream>
#include <numbers>
#include <variant>
#include <vector>

struct Circle {
    double radius = 0;
};

struct Rectangle {
    double width = 0;
    double height = 0;
};

using Shape = std::variant<Circle, Rectangle>;

double area(const Circle& c) { return std::numbers::pi * c.radius * c.radius; }
double area(const Rectangle& r) { return r.width * r.height; }

int main() {
    std::vector<Shape> shapes = {Circle{1.5}, Rectangle{4, 2.5}};
    for (const Shape& shape : shapes) {
        std::cout << std::visit([](const auto& s) { return area(s); }, shape) << "\n";
    }
    return 0;
}
