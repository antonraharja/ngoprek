// Chapter 16 example: capturing a copy, and capturing a reference.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o captures exercises/16/08-captures.cpp
// Run:     ./captures

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {3, 8, 1, 9, 4};

    int limit = 5;
    auto above = [limit](int n) { return n > limit; };
    limit = 0;
    std::cout << "above: " << std::ranges::count_if(numbers, above) << "\n";

    int calls = 0;
    std::ranges::sort(numbers, [&calls](int a, int b) {
        ++calls;
        return a < b;
    });
    std::cout << "sorted with " << calls << " comparisons\n";
    return 0;
}
