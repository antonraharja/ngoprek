// Homework 25, problem 3 -- solution: Triangle.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o add-triangle exercises/25/homework/solutions/03-add-triangle.cpp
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

class Triangle : public Shape {
public:
    Triangle(double base, double height) : base_(base), height_(height) {}
    double area() const override { return base_ * height_ / 2; }
    std::string name() const override { return "triangle"; }

private:
    double base_;
    double height_;
};

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Square>(3));
    shapes.push_back(std::make_unique<Triangle>(6, 4));

    double total = 0;
    for (const auto& shape : shapes) {
        std::cout << std::format("{}: {:.2f}\n", shape->name(), shape->area());
        total += shape->area();
    }
    std::cout << std::format("total: {:.2f}\n", total);
    return 0;
}
