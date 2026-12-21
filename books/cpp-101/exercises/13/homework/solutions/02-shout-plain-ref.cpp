// Homework 13, problem 2 -- solution: The right parameter. A wrong
// attempt with a reference that is not const. This file does not
// compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o shout-plain-ref exercises/13/homework/solutions/02-shout-plain-ref.cpp
// Run:     (does not compile)

#include <iostream>
#include <string>

void shout(std::string& text) {
    std::cout << text << "!\n";
}

int main() {
    shout("goal");
    return 0;
}
