// Chapter 17 example: returning several values in one struct.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o stats exercises/17/07-stats.cpp
// Run:     ./stats

#include <algorithm>
#include <format>
#include <iostream>
#include <vector>

struct Stats {
    int lowest = 0;
    int highest = 0;
    double average = 0;
};

// The vector must not be empty.
Stats summarise(const std::vector<int>& values) {
    Stats result{values[0], values[0], 0};
    int sum = 0;
    for (int value : values) {
        result.lowest = std::min(result.lowest, value);
        result.highest = std::max(result.highest, value);
        sum += value;
    }
    result.average = static_cast<double>(sum) / values.size();
    return result;
}

int main() {
    std::vector<int> scores = {72, 95, 64, 88};

    Stats stats = summarise(scores);
    std::cout << std::format("lowest {}, highest {}, average {:.1f}\n", stats.lowest,
                             stats.highest, stats.average);

    auto [low, high, average] = summarise({5, 3, 9});
    std::cout << std::format("lowest {}, highest {}, average {:.1f}\n", low, high, average);
    return 0;
}
