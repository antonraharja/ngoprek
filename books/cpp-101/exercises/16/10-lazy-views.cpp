// Chapter 16 example: a view does its work only when the loop asks
// for the next element.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o lazy-views exercises/16/10-lazy-views.cpp
// Run:     ./lazy-views

#include <iostream>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6};

    auto is_even = [](int n) {
        std::cout << "  test " << n << "\n";
        return n % 2 == 0;
    };

    auto evens = numbers | std::views::filter(is_even);
    std::cout << "view created\n";
    for (int n : evens | std::views::take(2)) {
        std::cout << "got " << n << "\n";
    }
    return 0;
}
