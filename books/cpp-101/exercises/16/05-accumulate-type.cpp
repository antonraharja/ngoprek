// Chapter 16 example: the start value of std::accumulate sets the
// type of the sum.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o accumulate-type exercises/16/05-accumulate-type.cpp
// Run:     ./accumulate-type

#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<double> prices = {1.5, 2.25, 0.75};
    std::cout << std::accumulate(prices.begin(), prices.end(), 0) << "\n";
    std::cout << std::accumulate(prices.begin(), prices.end(), 0.0) << "\n";
    return 0;
}
