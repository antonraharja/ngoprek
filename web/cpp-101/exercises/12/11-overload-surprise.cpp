// Chapter 12 example: an overload that converts the argument without
// asking.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o overload-surprise exercises/12/11-overload-surprise.cpp
// Run:     ./overload-surprise

#include <iostream>

int larger(int a, int b) {
    return a > b ? a : b;
}

int main() {
    std::cout << larger(4, 9) << "\n";
    std::cout << larger(4, 9.7) << "\n";
    return 0;
}
