// Chapter 05 example: how many bytes each type uses.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sizes exercises/05/05-sizes.cpp
// Run:     ./sizes

#include <iostream>
#include <string>

int main() {
    std::cout << "Size in bytes\n";
    std::cout << "int:         " << sizeof(int) << "\n";
    std::cout << "double:      " << sizeof(double) << "\n";
    std::cout << "bool:        " << sizeof(bool) << "\n";
    std::cout << "char:        " << sizeof(char) << "\n";
    std::cout << "std::string: " << sizeof(std::string) << "\n";
    return 0;
}
