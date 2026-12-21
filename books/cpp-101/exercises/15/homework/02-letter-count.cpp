// Homework 15, problem 2: Letter count.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o letter-count exercises/15/homework/02-letter-count.cpp
// Run:     ./letter-count

#include <iostream>
#include <map>
#include <string>

int main() {
    std::string text;
    std::getline(std::cin, text);
    // TODO: count each letter. Skip the spaces.
    std::cout << text.size() << "\n";
    return 0;
}
