// Chapter 05 example: braces refuse a conversion that loses
// information. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o narrowing-error exercises/05/13-narrowing-error.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    double price = 2.75;
    int whole{3.99};
    int whole_price{price};
    std::cout << whole << " " << whole_price << "\n";
    return 0;
}
