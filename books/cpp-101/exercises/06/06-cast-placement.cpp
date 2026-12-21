// Chapter 06 example: where the cast goes decides the result.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cast-placement exercises/06/06-cast-placement.cpp
// Run:     ./cast-placement

#include <iostream>

int main() {
    int total = 250;
    int count = 3;

    std::cout << static_cast<double>(total / count) << "\n";
    std::cout << static_cast<double>(total) / count << "\n";
    std::cout << total / 3.0 << "\n";
    std::cout << static_cast<int>(83.9) << "\n";
    return 0;
}
