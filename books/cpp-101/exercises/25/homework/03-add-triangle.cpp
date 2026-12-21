// Homework 25, problem 3: Triangle. Add a class without changing
// print or main's loop.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o add-triangle exercises/25/homework/03-add-triangle.cpp
// Run:     ./add-triangle

#include <format>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};

class Square : public Shape {
public:
    explicit Square(double side) : side_(side) {}
    double area() const override { return side_ * side_; }
    std::string name() const override { return "square"; }

private:
    double side_;
};

// TODO: a class Triangle with a base and a height.

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Square>(3));
    // TODO: add a triangle with base 6 and height 4.

    // TODO: print the total area after the loop.
    for (const auto& shape : shapes) {
        std::cout << std::format("{}: {:.2f}\n", shape->name(), shape->area());
    }
    return 0;
}
