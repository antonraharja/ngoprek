// Chapter 24 example: reading past the end of a vector.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o out-of-bounds exercises/24/03-out-of-bounds.cpp
// Run:     ./out-of-bounds

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {10, 20, 30};
    int sum = 0;
    for (std::size_t i = 0; i <= scores.size(); ++i) {
        sum += scores[i];
    }
    std::cout << sum << "\n";
    return 0;
}
