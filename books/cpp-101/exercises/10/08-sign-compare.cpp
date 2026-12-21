// Chapter 10 example: an int compared with size(). It compiles with a
// warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sign-compare exercises/10/08-sign-compare.cpp
// Run:     ./sign-compare

#include <iostream>
#include <string>

int main() {
    std::string word = "loop";

    for (int i = 0; i < word.size(); ++i) {
        std::cout << word[i];
    }
    std::cout << "\n";
    return 0;
}
