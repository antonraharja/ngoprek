// Chapter 11 example: the inner loop depends on the outer one.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o triangle exercises/11/03-triangle.cpp
// Run:     ./triangle

#include <iostream>

int main() {
    for (int row = 1; row <= 4; ++row) {
        for (int star = 0; star < row; ++star) {
            std::cout << "*";
        }
        std::cout << "\n";
    }
    return 0;
}
