// Homework 13, problem 2 -- solution: The right parameter.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o right-parameter exercises/13/homework/solutions/02-right-parameter.cpp
// Run:     ./right-parameter

#include <iostream>
#include <string>

void shout(const std::string& text) {
    std::cout << text << "!\n";
}

int word_length(const std::string& word) {
    return static_cast<int>(word.size());
}

int doubled(int number) {
    return number * 2;
}

void reset(int& counter) {
    counter = 0;
}

int main() {
    int counter = 7;
    shout("goal");
    std::cout << word_length("reference") << " " << doubled(21) << "\n";
    reset(counter);
    std::cout << counter << "\n";
    return 0;
}
