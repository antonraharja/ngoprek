// Homework 07, problem 4 -- solution: Swap names.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o swap-names exercises/07/homework/solutions/04-swap-names.cpp
// Run:     ./swap-names

#include <iostream>
#include <string>

int main() {
    std::string name = "Tanaka, Keiko";

    auto comma = name.find(", ");
    std::string last = name.substr(0, comma);
    std::string first = name.substr(comma + 2);
    std::cout << first + " " + last << "\n";
    return 0;
}
