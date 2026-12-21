// Chapter 22 example: a unique_ptr cannot be copied. This file does
// not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o copy-error exercises/22/04-copy-error.cpp
// Run:     (does not compile)

#include <memory>

int main() {
    auto first = std::make_unique<int>(5);
    auto second = first;
    return *second;
}
