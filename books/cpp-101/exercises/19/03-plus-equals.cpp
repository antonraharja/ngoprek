// Chapter 19 example: += as a member, + built from it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o plus-equals exercises/19/03-plus-equals.cpp
// Run:     ./plus-equals

#include <iostream>

struct Point {
    int x = 0;
    int y = 0;

    Point& operator+=(const Point& other) {
        x += other.x;
        y += other.y;
        return *this;
    }

    bool operator==(const Point&) const = default;
};

Point operator+(Point a, const Point& b) {
    a += b;
    return a;
}

Point operator*(const Point& point, int factor) {
    return {point.x * factor, point.y * factor};
}

std::ostream& operator<<(std::ostream& out, const Point& point) {
    return out << "(" << point.x << ", " << point.y << ")";
}

int main() {
    Point player;
    Point step{1, 2};
    for (int i = 0; i < 3; ++i) {
        player += step;
        std::cout << player << "\n";
    }

    Point jump = step * 3;
    std::cout << "step * 3 = " << jump << "\n";
    std::cout << "operator+ by name: " << operator+(step, step) << "\n";
    std::cout << std::boolalpha << (player == jump) << "\n";
    return 0;
}
