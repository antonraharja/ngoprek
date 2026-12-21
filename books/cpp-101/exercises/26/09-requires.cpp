// Chapter 26 example: a concept of your own, with requires.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o requires exercises/26/09-requires.cpp
// Run:     ./requires

#include <concepts>
#include <iostream>
#include <numbers>

template <typename T>
concept HasArea = requires(const T& shape) {
    { shape.area() } -> std::convertible_to<double>;
};

struct Circle {
    double radius = 0;
    double area() const { return std::numbers::pi * radius * radius; }
};

struct Square {
    double side = 0;
    double area() const { return side * side; }
};

void print_area(const HasArea auto& shape) {
    std::cout << "area: " << shape.area() << "\n";
}

int main() {
    print_area(Circle{1});
    print_area(Square{3});
    return 0;
}
