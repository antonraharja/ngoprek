// Chapter 06 example: integer division in an average, and the fix.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o average exercises/06/02-average.cpp
// Run:     ./average

#include <iostream>

int main() {
    int total = 250;
    int count = 3;

    double wrong = total / count;
    double right = static_cast<double>(total) / count;

    std::cout << "wrong: " << wrong << "\n";
    std::cout << "right: " << right << "\n";
    return 0;
}
