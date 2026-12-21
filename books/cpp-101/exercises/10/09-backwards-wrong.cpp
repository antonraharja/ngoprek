// Chapter 10 example: counting down with an unsigned variable never
// ends. It compiles with a warning, on purpose. Do not run it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o backwards-wrong exercises/10/09-backwards-wrong.cpp
// Run:     (do not run it, the loop does not end)

#include <cstddef>
#include <iostream>
#include <string>

int main() {
    std::string word = "loop";

    for (std::size_t i = word.size() - 1; i >= 0; --i) {
        std::cout << word[i];
    }
    std::cout << "\n";
    return 0;
}
