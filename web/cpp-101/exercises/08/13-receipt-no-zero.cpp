// Chapter 08 example: cents printed with {}.{} instead of {}.{:02},
// on purpose. 2500 cents comes out as 25.0.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o receipt-no-zero exercises/08/13-receipt-no-zero.cpp
// Run:     ./receipt-no-zero

#include <format>
#include <iostream>
#include <string>

int main() {
    int noodles = 2 * 1250;
    int tea = 850;
    int total = noodles + tea;

    std::string noodles_amount = std::format("{}.{}", noodles / 100, noodles % 100);
    std::string tea_amount = std::format("{}.{}", tea / 100, tea % 100);
    std::string total_amount = std::format("{}.{}", total / 100, total % 100);

    std::cout << std::format("[{:>10}]\n", noodles_amount);
    std::cout << std::format("[{:>10}]\n", tea_amount);
    std::cout << std::format("[{:>10}]\n", total_amount);
    return 0;
}
