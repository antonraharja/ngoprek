// Chapter 08 example: a value wider than its column is not cut off.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o too-narrow exercises/08/09-too-narrow.cpp
// Run:     ./too-narrow

#include <format>
#include <iostream>

int main() {
    std::cout << std::format("[{:<5}][{:>4}]\n", "Tea", 3);
    std::cout << std::format("[{:<5}][{:>4}]\n", "Noodles", 12345);
    return 0;
}
