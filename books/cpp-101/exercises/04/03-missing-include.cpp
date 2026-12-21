// Chapter 04 example: a missing #include. This file does not compile,
// on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-include exercises/04/03-missing-include.cpp
// Run:     (does not compile)

int main() {
    std::cout << "Ready.\n";
    return 0;
}
