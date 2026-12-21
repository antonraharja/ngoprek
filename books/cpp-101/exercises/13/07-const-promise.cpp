// Chapter 13 example: changing a value through a const reference.
// This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-promise exercises/13/07-const-promise.cpp
// Run:     (does not compile)

#include <string>

void shout(const std::string& text) {
    text += "!";
}

int main() {
    std::string word = "goal";
    shout(word);
    return 0;
}
