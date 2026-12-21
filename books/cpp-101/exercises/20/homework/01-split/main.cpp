// Homework 20, problem 1: Split it. Move the two functions into
// text.cpp, with their declarations in text.h.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o split main.cpp
// Run:     ./split

#include <iostream>
#include <string>

std::string repeat(const std::string& text, int times) {
    std::string result;
    for (int i = 0; i < times; ++i) {
        result += text;
    }
    return result;
}

std::string framed(const std::string& text) {
    std::string line = "+" + repeat("-", static_cast<int>(text.size()) + 2) + "+\n";
    return line + "| " + text + " |\n" + line;
}

int main() {
    std::cout << framed("Split me");
    return 0;
}
