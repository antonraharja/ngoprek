// Chapter 07 example: size() counts bytes, not letters.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o utf8 exercises/07/12-utf8.cpp
// Run:     ./utf8

#include <iostream>
#include <string>

int main() {
    std::string plain = "Cafe";
    std::string accented = "Café";

    std::cout << plain << ": " << plain.size() << "\n";
    std::cout << accented << ": " << accented.size() << "\n";
    return 0;
}
