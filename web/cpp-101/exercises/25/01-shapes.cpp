// Chapter 25 example: a common interface for different shapes.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o shapes exercises/25/01-shapes.cpp
// Run:     ./shapes

#include <format>
#include <iostream>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

class Shape {
public:
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual std::string name() const = 0;
};

class Circle : public Shape {
public:
    explicit Circle(double radius) : radius_(radius) {}
    double area() const override { return std::numbers::pi * radius_ * radius_; }
    std::string name() const override { return "circle"; }

private:
    double radius_;
};

class Rectangle : public Shape {
public:
    Rectangle(double width, double height) : width_(width), height_(height) {}
    double area() const override { return width_ * height_; }
    std::string name() const override { return "rectangle"; }

private:
    double width_;
    double height_;
};

void print(const Shape& shape) {
    std::cout << std::format("{}: {:.2f}\n", shape.name(), shape.area());
}

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(1.5));
    shapes.push_back(std::make_unique<Rectangle>(4, 2.5));

    for (const auto& shape : shapes) {
        print(*shape);
    }
    return 0;
}
