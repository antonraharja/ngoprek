// Chapter 27 example: value() checks, the star does not.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o optional-value exercises/27/11-optional-value.cpp
// Run:     ./optional-value

#include <iostream>
#include <optional>

int main() {
    std::optional<int> nothing;
    try {
        std::cout << nothing.value() << "\n";
    } catch (const std::bad_optional_access& error) {
        std::cout << "error: " << error.what() << "\n";
    }
    std::cout << nothing.value_or(-1) << "\n";
    return 0;
}
