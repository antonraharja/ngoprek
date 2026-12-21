// Homework 25, problem 3 -- solution: Triangle, a wrong attempt:
// const is missing from area. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o add-triangle-wrong exercises/25/homework/solutions/03-add-triangle-wrong.cpp
// Run:     ./add-triangle-wrong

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

class Triangle : public Shape {
public:
    Triangle(double base, double height) : base_(base), height_(height) {}
    double area() { return base_ * height_ / 2; }
    std::string name() const override { return "triangle"; }

private:
    double base_;
    double height_;
};

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Triangle>(6, 4));
    for (const auto& shape : shapes) {
        std::cout << std::format("{}: {:.2f}\n", shape->name(), shape->area());
    }
    return 0;
}
