// Chapter 12 example: a function that can reach its end without
// return. It compiles with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-return exercises/12/06-missing-return.cpp
// Run:     ./missing-return

#include <iostream>

int sign(int number) {
    if (number > 0) {
        return 1;
    }
    if (number < 0) {
        return -1;
    }
}

int main() {
    std::cout << sign(5) << " " << sign(-3) << " " << sign(0) << "\n";
    return 0;
}
