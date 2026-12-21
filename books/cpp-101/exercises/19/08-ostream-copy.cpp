// Chapter 19 example: operator<< without the references. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o ostream-copy exercises/19/08-ostream-copy.cpp
// Run:     (does not compile)

#include <iostream>

struct Point {
    int x = 0;
    int y = 0;
};

std::ostream operator<<(std::ostream out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}

int main() {
    std::cout << Point{1, 2} << "\n";
    return 0;
}
