// Chapter 16 example: algorithms that take a condition.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o conditions exercises/16/07-conditions.cpp
// Run:     ./conditions

#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> temperatures = {29, 31, 34, 30, 36, 28};
    auto is_hot = [](int t) { return t >= 33; };

    std::cout << std::boolalpha;
    std::cout << "any hot day: " << std::ranges::any_of(temperatures, is_hot) << "\n";
    std::cout << "all hot: " << std::ranges::all_of(temperatures, is_hot) << "\n";
    std::cout << "none below 20: "
              << std::ranges::none_of(temperatures, [](int t) { return t < 20; }) << "\n";
    std::cout << "hot days: " << std::ranges::count_if(temperatures, is_hot) << "\n";

    auto first_hot = std::ranges::find_if(temperatures, is_hot);
    if (first_hot != temperatures.end()) {
        std::cout << "first hot day: day " << first_hot - temperatures.begin() + 1 << "\n";
    }

    std::erase_if(temperatures, is_hot);
    for (int t : temperatures) {
        std::cout << t << " ";
    }
    std::cout << "\n";
    return 0;
}
