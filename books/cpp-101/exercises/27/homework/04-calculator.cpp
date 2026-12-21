// Homework 27, problem 4: Calculator for whole lines.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o calculator exercises/27/homework/04-calculator.cpp
// Run:     ./calculator

#include <iostream>
#include <string>

int main() {
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line)) {
        // TODO: calculate lines such as "3 + 4 * 2", from left to
        // right, and report mistakes without ending the program.
        std::cout << line.size() << " characters\n";
    }
    std::cout << "\n";
    return 0;
}
