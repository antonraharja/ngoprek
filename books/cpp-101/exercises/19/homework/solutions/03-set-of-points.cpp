// Homework 19, problem 3 -- solution: Visited squares.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o set-of-points exercises/19/homework/solutions/03-set-of-points.cpp
// Run:     ./set-of-points

#include <compare>
#include <iostream>
#include <set>
#include <string>

struct Point {
    int x = 0;
    int y = 0;

    auto operator<=>(const Point&) const = default;
};

int main() {
    std::string moves = "RRULLDR";

    Point robot;
    std::set<Point> visited = {robot};
    for (char move : moves) {
        switch (move) {
        case 'R':
            ++robot.x;
            break;
        case 'L':
            --robot.x;
            break;
        case 'U':
            ++robot.y;
            break;
        case 'D':
            --robot.y;
            break;
        }
        visited.insert(robot);
    }
    std::cout << visited.size() << " squares\n";
    return 0;
}
