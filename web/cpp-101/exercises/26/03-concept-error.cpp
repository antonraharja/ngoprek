// Chapter 26 example: a type that does not fit. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o concept-error exercises/26/03-concept-error.cpp
// Run:     (does not compile)

#include <concepts>
#include <string>
#include <vector>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <Number T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (const T& value : values) {
        total += value;
    }
    return total;
}

int main() {
    std::vector<std::string> names = {"Keiko", "Arif"};
    sum(names);
    return 0;
}
