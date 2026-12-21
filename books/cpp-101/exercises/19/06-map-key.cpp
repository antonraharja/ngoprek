// Chapter 19 example: your own type as the key of a map.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o map-key exercises/19/06-map-key.cpp
// Run:     ./map-key

#include <compare>
#include <iostream>
#include <map>
#include <string>

struct Point {
    int x = 0;
    int y = 0;

    auto operator<=>(const Point&) const = default;
};

int main() {
    std::map<Point, std::string> pieces;
    pieces[{4, 0}] = "king";
    pieces[{0, 0}] = "rook";
    pieces[{3, 0}] = "queen";
    pieces[{0, 1}] = "pawn";

    for (const auto& [square, piece] : pieces) {
        std::cout << "(" << square.x << ", " << square.y << ") " << piece << "\n";
    }
    std::cout << std::boolalpha << pieces.contains({3, 0}) << "\n";
    return 0;
}
