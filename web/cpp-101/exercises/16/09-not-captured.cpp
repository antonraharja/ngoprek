// Chapter 16 example: a lambda that uses a variable it did not
// capture. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o not-captured exercises/16/09-not-captured.cpp
// Run:     (does not compile)

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {3, 8, 1, 9, 4};
    int limit = 5;
    auto above = [](int n) { return n > limit; };
    std::cout << std::ranges::count_if(numbers, above) << "\n";
    return 0;
}
