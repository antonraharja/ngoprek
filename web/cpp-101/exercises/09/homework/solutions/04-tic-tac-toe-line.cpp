// Homework 09, problem 4 -- solution: Tic-tac-toe line.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o tic-tac-toe-line exercises/09/homework/solutions/04-tic-tac-toe-line.cpp
// Run:     ./tic-tac-toe-line

#include <iostream>
#include <string>

int main() {
    std::string line;
    std::cout << "Three characters (X, O or .): ";
    std::cin >> line;

    if (line.size() != 3 || line.find_first_not_of("XO.") != std::string::npos) {
        std::cout << "not a valid line\n";
    } else if (line == "XXX" || line == "OOO") {
        std::cout << line[0] << " wins\n";
    } else if (line.find('.') != std::string::npos) {
        std::cout << "still open\n";
    } else {
        std::cout << "nobody\n";
    }
    return 0;
}
