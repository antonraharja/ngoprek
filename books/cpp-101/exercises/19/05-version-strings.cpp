// Chapter 19 example: versions as text sort in the wrong order.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o version-strings exercises/19/05-version-strings.cpp
// Run:     ./version-strings

#include <algorithm>
#include <compare>
#include <iostream>
#include <string>
#include <vector>

struct Version {
    int major_number = 0;
    int minor_number = 0;
    int patch = 0;

    auto operator<=>(const Version&) const = default;
};

int main() {
    std::vector<std::string> texts = {"1.10.0", "1.2.5", "1.9.0"};
    std::ranges::sort(texts);
    for (const std::string& text : texts) {
        std::cout << text << "  ";
    }
    std::cout << "(as text)\n";

    std::vector<Version> versions = {{1, 10, 0}, {1, 2, 5}, {1, 9, 0}};
    std::ranges::sort(versions);
    for (const auto& [a, b, c] : versions) {
        std::cout << a << "." << b << "." << c << "  ";
    }
    std::cout << "(as Version)\n";

    Version old_one{1, 2, 5};
    Version new_one{1, 10, 0};
    auto result = old_one <=> new_one;
    std::cout << std::boolalpha;
    std::cout << "less: " << (result < 0) << ", equal: " << (result == 0)
              << ", greater: " << (result > 0) << "\n";
    return 0;
}
