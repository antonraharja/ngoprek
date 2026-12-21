// Chapter 09 example: homework 4, wrong attempt: three equal
// characters, dots included.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o tic-tac-toe-equal exercises/09/20-tic-tac-toe-equal.cpp
// Run:     ./tic-tac-toe-equal

#include <iostream>
#include <string>

int main() {
    std::string line;
    std::cout << "Three characters (X, O or .): ";
    std::cin >> line;

    if (line[0] == line[1] && line[1] == line[2]) {
        std::cout << line[0] << " wins\n";
    } else if (line.find('.') != std::string::npos) {
        std::cout << "still open\n";
    } else {
        std::cout << "nobody\n";
    }
    return 0;
}
