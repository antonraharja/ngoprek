// Homework 26, problem 2: Print all.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o print-all exercises/26/homework/02-print-all.cpp
// Run:     ./print-all

#include <iostream>
#include <ranges>
#include <vector>

// TODO: write print_all(range), which prints the elements of any
// range as [1, 2, 3].

int main() {
    std::vector<int> numbers = {1, 2, 3};
    std::cout << numbers.size() << "\n";
    return 0;
}
