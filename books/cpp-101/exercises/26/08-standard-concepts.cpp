// Chapter 26 example: a standard concept, and a type that fits it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o standard-concepts exercises/26/08-standard-concepts.cpp
// Run:     ./standard-concepts

#include <concepts>
#include <iostream>
#include <vector>

struct Point {
    int x = 0;
    int y = 0;
    bool operator==(const Point&) const = default;
};

template <std::equality_comparable T>
bool contains(const std::vector<T>& values, const T& wanted) {
    for (const T& value : values) {
        if (value == wanted) {
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<Point> points = {{1, 2}, {3, 4}};
    std::cout << std::boolalpha;
    std::cout << contains(points, Point{3, 4}) << "\n";
    std::cout << contains(points, Point{4, 3}) << "\n";
    return 0;
}
