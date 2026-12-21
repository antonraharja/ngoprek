// Chapter 09 example: the conditional operator picks one of two
// values.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o plural exercises/09/14-plural.cpp
// Run:     ./plural

#include <iostream>
#include <string>

int main() {
    int apples = 0;
    std::cout << "Apples: ";
    std::cin >> apples;

    std::string word = apples == 1 ? "apple" : "apples";
    std::cout << "You have " << apples << " " << word << ".\n";

    std::cout << "That is " << (apples > 10 ? "a lot" : "not many") << ".\n";
    return 0;
}
