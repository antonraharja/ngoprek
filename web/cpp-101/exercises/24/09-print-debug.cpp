// Chapter 24 example: printing values to std::cerr while looking for
// a bug.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o print-debug exercises/24/09-print-debug.cpp
// Run:     ./print-debug

#include <iostream>
#include <vector>

int highest(const std::vector<int>& values) {
    int best = 0;
    for (int value : values) {
        std::cerr << "value " << value << ", best " << best << "\n";
        if (value > best) {
            best = value;
        }
    }
    return best;
}

int main() {
    std::vector<int> temperatures = {-5, -2, -9};
    std::cout << highest(temperatures) << "\n";
    return 0;
}
