// Chapter 19 example: a map key without an order. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-order exercises/19/07-no-order.cpp
// Run:     (does not compile)

#include <map>
#include <string>

struct Point {
    int x = 0;
    int y = 0;
};

int main() {
    std::map<Point, std::string> pieces;
    pieces[{4, 0}] = "king";
    return 0;
}
