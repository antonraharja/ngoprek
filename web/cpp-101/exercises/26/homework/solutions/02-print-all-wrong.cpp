// Homework 26, problem 2 -- solution: Print all, a wrong attempt: a
// comma after every element.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o print-all-wrong exercises/26/homework/solutions/02-print-all-wrong.cpp
// Run:     ./print-all-wrong

#include <iostream>
#include <ranges>
#include <vector>

void print_all(const std::ranges::range auto& values) {
    std::cout << "[";
    for (const auto& value : values) {
        std::cout << value << ", ";
    }
    std::cout << "]\n";
}

int main() {
    print_all(std::vector<int>{1, 2, 3});
    print_all(std::vector<int>{});
    return 0;
}
