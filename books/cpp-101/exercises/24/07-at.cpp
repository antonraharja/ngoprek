// Chapter 24 example: at checks the position and throws an exception.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o at exercises/24/07-at.cpp
// Run:     ./at

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {10, 20, 30};
    int sum = 0;
    for (std::size_t i = 0; i <= scores.size(); ++i) {
        sum += scores.at(i);
    }
    std::cout << sum << "\n";
    return 0;
}
