// Chapter 09 example: = in place of ==. It compiles with a warning,
// on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o single-equals exercises/09/05-single-equals.cpp
// Run:     ./single-equals

#include <iostream>

int main() {
    int score = 0;
    if (score = 10) {
        std::cout << "You win with " << score << "\n";
    }
    return 0;
}
