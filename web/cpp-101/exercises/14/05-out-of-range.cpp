// Chapter 14 example: at() checks the position. It stops with an
// error, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o out-of-range exercises/14/05-out-of-range.cpp
// Run:     ./out-of-range

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {10, 20, 30};
    std::cout << scores.at(3) << "\n";
    return 0;
}
