// Homework 17, problem 1 -- solution: Rectangle.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o rectangle exercises/17/homework/solutions/01-rectangle.cpp
// Run:     ./rectangle

#include <iostream>

struct Rectangle {
    int width = 0;
    int height = 0;
};

int area(const Rectangle& shape) {
    return shape.width * shape.height;
}

bool is_square(const Rectangle& shape) {
    return shape.width == shape.height;
}

int main() {
    Rectangle screen{1920, 1080};
    Rectangle tile{.width = 32, .height = 32};

    std::cout << std::boolalpha;
    std::cout << area(screen) << " " << is_square(screen) << "\n";
    std::cout << area(tile) << " " << is_square(tile) << "\n";
    return 0;
}
