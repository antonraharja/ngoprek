// Chapter 15 example: std::unordered_map is used like a map, but its
// order is not sorted.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o unordered exercises/15/10-unordered.cpp
// Run:     ./unordered

#include <iostream>
#include <map>
#include <string>
#include <unordered_map>

int main() {
    std::map<std::string, int> sorted;
    std::unordered_map<std::string, int> unsorted;
    for (const std::string fruit : {"pear", "apple", "mango", "kiwi", "banana"}) {
        sorted[fruit] = static_cast<int>(fruit.size());
        unsorted[fruit] = static_cast<int>(fruit.size());
    }

    for (const auto& [fruit, length] : sorted) {
        std::cout << fruit << " ";
    }
    std::cout << "\n";
    for (const auto& [fruit, length] : unsorted) {
        std::cout << fruit << " ";
    }
    std::cout << "\n";
    return 0;
}
