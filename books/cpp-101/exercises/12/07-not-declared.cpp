// Chapter 12 example: calling a function above its definition. This
// file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o not-declared exercises/12/07-not-declared.cpp
// Run:     (does not compile)

#include <iostream>

int main() {
    std::cout << cube(3) << "\n";
    return 0;
}

int cube(int number) {
    return number * number * number;
}
