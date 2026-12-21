// Chapter 06 example: how exact a double is, and money as whole
// numbers.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o precision exercises/06/12-precision.cpp
// Run:     ./precision

#include <iomanip>
#include <iostream>

int main() {
    std::cout << 0.1 << "\n";
    std::cout << std::setprecision(17) << 0.1 << "\n";
    std::cout << 0.1 + 0.2 << "\n";

    double big = 10'000'000'000'000'000.0;
    std::cout << std::boolalpha << "big + 1 == big: " << (big + 1 == big) << "\n";

    int price_cents = 1999;
    int count = 3;
    int total_cents = price_cents * count;
    std::cout << "total: " << total_cents / 100 << "." << total_cents % 100 << "\n";
    return 0;
}
