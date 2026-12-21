// Chapter 25 example: the difference between a virtual and a normal
// function.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o virtual-or-not exercises/25/06-virtual-or-not.cpp
// Run:     ./virtual-or-not

#include <iostream>
#include <string>

class Shape {
public:
    virtual ~Shape() = default;
    std::string kind() const { return "shape"; }             // normal
    virtual std::string name() const { return "shape"; }     // virtual
};

class Circle : public Shape {
public:
    std::string kind() const { return "circle"; }
    std::string name() const override { return "circle"; }
};

void describe(const Shape& shape) {
    std::cout << "kind: " << shape.kind() << ", name: " << shape.name() << "\n";
}

int main() {
    Circle circle;
    std::cout << "kind: " << circle.kind() << ", name: " << circle.name() << "\n";
    describe(circle);
    return 0;
}
