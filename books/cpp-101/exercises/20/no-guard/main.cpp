// Chapter 20 example: a header included twice. This folder does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-guard main.cpp
// Run:     (does not compile)

#include "line.h"
#include "point.h"

#include <iostream>

int main() {
    Line line{{0, 0}, {3, 4}};
    Point middle{1, 2};
    std::cout << line.end.x << " " << middle.y << "\n";
    return 0;
}
