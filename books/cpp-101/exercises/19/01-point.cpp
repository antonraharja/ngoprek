// Chapter 19 example: operators for your own type.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o point exercises/19/01-point.cpp
// Run:     ./point

#include <iostream>

struct Point {
    int x = 0;
    int y = 0;

    bool operator==(const Point&) const = default;
};

Point operator+(const Point& a, const Point& b) {
    return {a.x + b.x, a.y + b.y};
}

std::ostream& operator<<(std::ostream& out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}

int main() {
    Point player{2, 3};
    Point step{1, 0};

    Point target = player + step;
    std::cout << player << " + " << step << " = " << target << "\n";
    std::cout << std::boolalpha << (target == Point{3, 3}) << "\n";
    return 0;
}
