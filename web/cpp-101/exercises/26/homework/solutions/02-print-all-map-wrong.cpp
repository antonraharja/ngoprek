// Homework 26, problem 2 -- solution: Print all, a wrong attempt: a
// map holds pairs, and a pair has no <<. This file does not compile,
// on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o print-all-map-wrong exercises/26/homework/solutions/02-print-all-map-wrong.cpp
// Run:     ./print-all-map-wrong

#include <iostream>
#include <map>
#include <ranges>
#include <string>

void print_all(const std::ranges::range auto& values) {
    std::cout << "[";
    bool first = true;
    for (const auto& value : values) {
        if (!first) {
            std::cout << ", ";
        }
        std::cout << value;
        first = false;
    }
    std::cout << "]\n";
}

int main() {
    std::map<std::string, int> ages = {{"Keiko", 16}, {"Arif", 17}};
    print_all(ages);
    return 0;
}
