// Chapter 22 example: a loop that copies unique_ptrs. This file does
// not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o loop-copy-error exercises/22/08-loop-copy-error.cpp
// Run:     (does not compile)

#include <iostream>
#include <memory>
#include <vector>

int main() {
    std::vector<std::unique_ptr<int>> numbers;
    numbers.push_back(std::make_unique<int>(5));
    for (auto number : numbers) {
        std::cout << *number << "\n";
    }
    return 0;
}
