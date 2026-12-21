// Homework 16, problem 3 -- solution: Replace the loops.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o replace-loops exercises/16/homework/solutions/03-replace-loops.cpp
// Run:     ./replace-loops

#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::vector<int> ages = {15, 12, 18, 21, 9};

    auto adults = std::ranges::count_if(ages, [](int age) { return age >= 18; });
    int youngest = std::ranges::min(ages);
    int sum = std::accumulate(ages.begin(), ages.end(), 0);

    std::cout << adults << " " << youngest << " " << sum << "\n";
    return 0;
}
