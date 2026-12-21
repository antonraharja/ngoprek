// Chapter 15 example: [] on a const map. This file does not compile,
// on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-map exercises/15/06-const-map.cpp
// Run:     (does not compile)

#include <iostream>
#include <map>
#include <string>

int main() {
    const std::map<std::string, int> stock = {{"rice", 12}, {"tea", 4}};
    std::cout << stock["tea"] << "\n";
    return 0;
}
