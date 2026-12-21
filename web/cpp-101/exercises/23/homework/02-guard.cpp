// Homework 23, problem 2: Indentation guard.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o guard exercises/23/homework/02-guard.cpp
// Run:     ./guard

#include <iostream>
#include <string>

int depth = 0;

void line(const std::string& text) {
    std::cout << std::string(depth * 2, ' ') << text << "\n";
}

// TODO: a class Indent that adds 1 to depth when it is created and
// takes it away again when it is destroyed.

int main() {
    line("shopping");
    line("fruit");
    line("apples");
    line("bread");
    return 0;
}
