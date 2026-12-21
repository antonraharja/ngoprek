// Chapter 14 example: reading any number of values, then calculating.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o average exercises/14/03-average.cpp
// Run:     ./average

#include <format>
#include <iostream>
#include <vector>

double average(const std::vector<double>& values) {
    if (values.empty()) {
        return 0;
    }
    double sum = 0;
    for (double value : values) {
        sum += value;
    }
    return sum / static_cast<double>(values.size());
}

int main() {
    std::vector<double> temperatures;
    double value = 0;
    while (std::cin >> value) {
        temperatures.push_back(value);
    }
    std::cout << std::format("{} values, average {:.1f}\n",
                             temperatures.size(), average(temperatures));
    return 0;
}
