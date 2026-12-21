// Chapter 05 example: how many bytes each type uses.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sizes exercises/05/05-sizes.cpp
// Run:     ./sizes

#include <iostream>
#include <string>

int main() {
    std::cout << "int:         " << sizeof(int) << " bytes\n";
    std::cout << "double:      " << sizeof(double) << " bytes\n";
    std::cout << "bool:        " << sizeof(bool) << " bytes\n";
    std::cout << "char:        " << sizeof(char) << " bytes\n";
    std::cout << "std::string: " << sizeof(std::string) << " bytes\n";
    return 0;
}
