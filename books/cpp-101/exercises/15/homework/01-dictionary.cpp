// Homework 15, problem 1: Dictionary.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dictionary exercises/15/homework/01-dictionary.cpp
// Run:     ./dictionary

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, std::string> dictionary = {
        {"cat", "kucing"}, {"house", "rumah"}, {"water", "air"}};
    // TODO: read words until the input ends and translate each one.
    std::cout << dictionary.size() << " words\n";
    return 0;
}
