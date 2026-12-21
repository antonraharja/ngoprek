// Chapter 19 example: all comparisons from one line.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o version exercises/19/02-version.cpp
// Run:     ./version

#include <algorithm>
#include <compare>
#include <iostream>
#include <vector>

struct Version {
    int major_number = 0;
    int minor_number = 0;
    int patch = 0;

    auto operator<=>(const Version&) const = default;
};

int main() {
    std::vector<Version> versions = {{1, 10, 0}, {1, 2, 5}, {1, 2, 0}};
    std::ranges::sort(versions);
    for (const auto& [a, b, c] : versions) {
        std::cout << a << "." << b << "." << c << "\n";
    }
    std::cout << std::boolalpha << (versions[0] < versions[1]) << "\n";
    return 0;
}
