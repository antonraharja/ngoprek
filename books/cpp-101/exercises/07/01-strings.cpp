// Chapter 07 example: joining, measuring and indexing strings.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o strings exercises/07/01-strings.cpp
// Run:     ./strings

#include <iostream>
#include <string>

int main() {
    std::string first = "Keiko";
    std::string last = "Tanaka";

    std::string full = first + " " + last;
    full += "!";

    std::cout << full << "\n";
    std::cout << "length: " << full.size() << "\n";
    std::cout << "first character: " << full[0] << "\n";
    std::cout << "last character: " << full.back() << "\n";

    full[0] = 'R';
    std::cout << full << "\n";
    return 0;
}
