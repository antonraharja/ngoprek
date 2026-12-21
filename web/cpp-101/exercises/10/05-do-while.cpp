// Chapter 10 example: while checks first, do-while checks after the
// first round.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o do-while exercises/10/05-do-while.cpp
// Run:     ./do-while

#include <iostream>

int main() {
    int count = 0;

    std::cout << "while:\n";
    while (count > 0) {
        std::cout << "  count is " << count << "\n";
        --count;
    }

    std::cout << "do-while:\n";
    do {
        std::cout << "  count is " << count << "\n";
        --count;
    } while (count > 0);

    std::cout << "count is now " << count << "\n";
    return 0;
}
