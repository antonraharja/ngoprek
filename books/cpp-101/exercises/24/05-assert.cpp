// Chapter 24 example: an assert that fails, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o assert exercises/24/05-assert.cpp
// Run:     ./assert

#include <cassert>
#include <iostream>
#include <vector>

double average(const std::vector<int>& values) {
    assert(!values.empty());
    double sum = 0;
    for (int value : values) {
        sum += value;
    }
    return sum / static_cast<double>(values.size());
}

int main() {
    std::cout << average({4, 6}) << "\n";
    std::cout << average({}) << "\n";
    return 0;
}
