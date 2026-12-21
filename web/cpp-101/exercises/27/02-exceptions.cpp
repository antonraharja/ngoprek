// Chapter 27 example: throwing and catching.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o exceptions exercises/27/02-exceptions.cpp
// Run:     ./exceptions

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class Fraction {
public:
    Fraction(int top, int bottom) : top_(top), bottom_(bottom) {
        if (bottom == 0) {
            throw std::invalid_argument("the bottom of a fraction cannot be 0");
        }
    }
    double value() const { return static_cast<double>(top_) / bottom_; }

private:
    int top_;
    int bottom_;
};

double half_of(int top, int bottom) {
    Fraction fraction(top, bottom);
    std::cout << "(created)\n";
    return fraction.value() / 2;
}

int main() {
    try {
        std::cout << half_of(3, 4) << "\n";
        std::cout << half_of(1, 0) << "\n";
        std::cout << "never printed\n";
    } catch (const std::invalid_argument& error) {
        std::cout << "error: " << error.what() << "\n";
    }
    std::cout << "the program goes on\n";
    return 0;
}
