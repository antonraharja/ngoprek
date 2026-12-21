// Chapter 16 example: filter and transform with views.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o views exercises/16/03-views.cpp
// Run:     ./views

#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6};

    auto is_even = [](int n) { return n % 2 == 0; };
    auto square = [](int n) { return n * n; };

    for (int n : numbers | std::views::filter(is_even) | std::views::transform(square)) {
        std::cout << n << " ";
    }
    std::cout << "\n";

    for (int n : numbers | std::views::reverse | std::views::take(3)) {
        std::cout << n << " ";
    }
    std::cout << "\n";
    return 0;
}
