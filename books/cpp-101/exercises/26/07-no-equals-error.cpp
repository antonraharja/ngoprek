// Chapter 26 example: a type that the template body cannot work with.
// This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-equals-error exercises/26/07-no-equals-error.cpp
// Run:     (does not compile)

#include <vector>

struct Point {
    int x = 0;
    int y = 0;
};

template <typename T>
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
    return contains(points, Point{3, 4}) ? 0 : 1;
}
