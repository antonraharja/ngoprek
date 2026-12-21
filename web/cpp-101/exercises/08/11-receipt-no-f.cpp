// Chapter 08 example: {:10.2} without f counts significant digits, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o receipt-no-f exercises/08/11-receipt-no-f.cpp
// Run:     ./receipt-no-f

#include <format>
#include <iostream>

int main() {
    std::cout << std::format("[{:10.2}]\n", 25.0);
    std::cout << std::format("[{:10.2}]\n", 33.5);
    std::cout << std::format("[{:10.2f}]\n", 33.5);
    return 0;
}
