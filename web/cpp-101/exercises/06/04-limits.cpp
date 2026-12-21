// Chapter 06 example: the range of int, and the precision of double.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o limits exercises/06/04-limits.cpp
// Run:     ./limits

#include <cstdint>
#include <iostream>
#include <limits>

int main() {
    std::cout << "largest int: " << std::numeric_limits<int>::max() << "\n";

    std::int64_t people = 8'000'000'000;
    std::cout << "people: " << people << "\n";

    double sum = 0.1 + 0.2;
    std::cout << std::boolalpha << "0.1 + 0.2 == 0.3: " << (sum == 0.3) << "\n";
    return 0;
}
