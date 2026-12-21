// Chapter 09 example: an if without braces. The indentation lies. It
// compiles with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o misleading-indent exercises/09/06-misleading-indent.cpp
// Run:     ./misleading-indent

#include <iostream>

int main() {
    int age = 30;

    if (age < 12)
        std::cout << "Child ticket: 20000\n";
        std::cout << "Children must come with a parent.\n";

    std::cout << "Enjoy the show.\n";
    return 0;
}
