// Chapter 05 example: the ways to give a starting value.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o braces exercises/05/10-braces.cpp
// Run:     ./braces

#include <iostream>
#include <string>

int main() {
    int a = 3;
    int b{3};
    int c{};
    double d{};
    bool e{};
    std::string f{};

    std::cout << a << " " << b << " " << c << " " << d << " " << e << "\n";
    std::cout << "[" << f << "]\n";
    return 0;
}
