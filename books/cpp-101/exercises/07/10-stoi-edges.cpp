// Chapter 07 example: what std::stoi and std::to_string do with
// unusual values. The last line stops the program, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o stoi-edges exercises/07/10-stoi-edges.cpp
// Run:     ./stoi-edges

#include <iostream>
#include <string>

int main() {
    std::cout << std::stoi("42abc") << "\n";
    std::cout << std::stoi("   7") << "\n";
    std::cout << std::stoi("-15") << "\n";
    std::cout << std::stoi("3.99") << "\n";
    std::cout << std::to_string(3.5) << "\n";
    std::cout << std::stoi("abc") << "\n";
    std::cout << "not reached\n";
    return 0;
}
