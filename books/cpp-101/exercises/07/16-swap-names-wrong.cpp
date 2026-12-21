// Chapter 07 example: skipping only the comma leaves a space, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o swap-names-wrong exercises/07/16-swap-names-wrong.cpp
// Run:     ./swap-names-wrong

#include <iostream>
#include <string>

int main() {
    std::string name = "Tanaka, Keiko";

    auto comma = name.find(',');
    std::string last = name.substr(0, comma);
    std::string first = name.substr(comma + 1);
    std::cout << "[" << first + " " + last << "]\n";
    return 0;
}
