// Chapter 24 example: a logic error to look at in gdb.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o debug-me exercises/24/04-debug-me.cpp
// Run:     ./debug-me

#include <iostream>
#include <vector>

int highest(const std::vector<int>& values) {
    int best = 0;
    for (int value : values) {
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
