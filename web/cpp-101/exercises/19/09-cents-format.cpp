// Chapter 19 example: printing cents with and without :02.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cents-format exercises/19/09-cents-format.cpp
// Run:     ./cents-format

#include <format>
#include <iostream>

int main() {
    for (long long cents : {1250LL, 305LL, 7LL}) {
        std::cout << std::format("{:>5} cents: {}.{}  or  {}.{:02}\n", cents, cents / 100,
                                 cents % 100, cents / 100, cents % 100);
    }
    return 0;
}
