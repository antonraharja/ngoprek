// Chapter 26 example: one function for many types.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o template exercises/26/01-template.cpp
// Run:     ./template

#include <iostream>
#include <string>
#include <vector>

template <typename T>
bool contains(const std::vector<T>& values, const T& wanted) {
    for (const T& value : values) {
        if (value == wanted) {
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<int> numbers = {3, 1, 4};
    std::vector<std::string> names = {"Keiko", "Arif"};

    std::cout << std::boolalpha;
    std::cout << contains(numbers, 4) << "\n";
    std::cout << contains(names, std::string("Budi")) << "\n";
    return 0;
}
