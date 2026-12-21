// Chapter 27 example: the first matching catch wins. This file gives
// a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o catch-order exercises/27/08-catch-order.cpp
// Run:     ./catch-order

#include <iostream>
#include <stdexcept>

int main() {
    try {
        throw std::invalid_argument("bad input");
    } catch (const std::exception& error) {
        std::cout << "general: " << error.what() << "\n";
    } catch (const std::invalid_argument& error) {
        std::cout << "invalid argument: " << error.what() << "\n";
    }
    return 0;
}
