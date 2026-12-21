// Chapter 26 example: sum without a concept: strings get through, and
// the program fails while running.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-concept exercises/26/11-no-concept.cpp
// Run:     ./no-concept

#include <iostream>
#include <string>
#include <vector>

template <typename T>
T sum(const std::vector<T>& values) {
    T total = 0;
    for (const T& value : values) {
        total += value;
    }
    return total;
}

int main() {
    std::vector<std::string> names = {"Keiko", "Arif"};
    std::cout << sum(names) << "\n";
    return 0;
}
