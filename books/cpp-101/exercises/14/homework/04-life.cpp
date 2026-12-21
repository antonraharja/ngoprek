// Homework 14, problem 4: Neighbours.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o life exercises/14/homework/04-life.cpp
// Run:     ./life

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> field = {
        "*..*",
        "....",
        ".*..",
    };
    // TODO: print the field with numbers in place of the dots.
    for (const std::string& row : field) {
        std::cout << row << "\n";
    }
    return 0;
}
