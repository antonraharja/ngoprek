// Homework 26, problem 2 -- solution: Print all.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o print-all exercises/26/homework/solutions/02-print-all.cpp
// Run:     ./print-all

#include <iostream>
#include <ranges>
#include <set>
#include <string>
#include <vector>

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
    print_all(std::vector<int>{1, 2, 3});
    print_all(std::set<std::string>{"pear", "apple"});
    print_all(std::string("abc"));
    return 0;
}
