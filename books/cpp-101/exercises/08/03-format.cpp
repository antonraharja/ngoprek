// Chapter 08 example: std::format.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o format exercises/08/03-format.cpp
// Run:     ./format

#include <format>
#include <iostream>
#include <string>

int main() {
    std::string item = "Noodles";
    int count = 3;
    double price = 12.5;

    std::cout << std::format("{} x {} = {}\n", count, item, count * price);
    std::cout << std::format("{:.2f}\n", count * price);
    std::cout << std::format("[{:>10}]\n", item);
    std::cout << std::format("[{:<10}]\n", item);
    std::cout << std::format("[{:^10}]\n", item);
    std::cout << std::format("[{:05}]\n", count);
    return 0;
}
