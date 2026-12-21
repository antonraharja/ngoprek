// Chapter 13 example: reading a large value without copying it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-reference exercises/13/02-const-reference.cpp
// Run:     ./const-reference

#include <iostream>
#include <string>

int count_letter(const std::string& text, char wanted) {
    int count = 0;
    for (char letter : text) {
        if (letter == wanted) {
            ++count;
        }
    }
    return count;
}

int main() {
    std::string story = "the cat sat on the mat";
    std::cout << count_letter(story, 't') << "\n";
    std::cout << count_letter("tattoo", 't') << "\n";
    return 0;
}
