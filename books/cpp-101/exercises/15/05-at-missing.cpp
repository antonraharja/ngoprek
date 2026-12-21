// Chapter 15 example: at() with a missing key stops the program, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o at-missing exercises/15/05-at-missing.cpp
// Run:     ./at-missing

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> stock = {{"rice", 12}, {"tea", 4}};
    std::cout << "tea: " << stock.at("tea") << "\n";
    std::cout << "coffee: " << stock.at("coffee") << "\n";
    return 0;
}
