// Homework 23, problem 2 -- solution: Indentation guard, a wrong
// attempt: guards without a name.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o guard-unnamed exercises/23/homework/solutions/02-guard-unnamed.cpp
// Run:     ./guard-unnamed

#include <iostream>
#include <string>

// A changeable global variable, which Chapter 12 advises against. It
// keeps this exercise short: every Indent changes the same depth.
int depth = 0;

void line(const std::string& text) {
    std::cout << std::string(depth * 2, ' ') << text << "\n";
}

class Indent {
public:
    Indent() { ++depth; }
    ~Indent() { --depth; }
    Indent(const Indent&) = delete;
    Indent& operator=(const Indent&) = delete;
};

int main() {
    line("shopping");
    Indent();  // no name: ends at the semicolon
    line("fruit");
    {
        Indent();
        line("apples");
    }
    line("bread");
    return 0;
}
