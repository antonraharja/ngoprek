// Homework 28, problem 1 -- solution: Number the lines.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o number-lines exercises/28/homework/solutions/01-number-lines.cpp
// Run:     ./number-lines

#include <format>
#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " FILE\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << argv[0] << ": cannot open " << argv[1] << "\n";
        return 1;
    }
    std::string line;
    for (int number = 1; std::getline(file, line); ++number) {
        std::cout << std::format("{:>4}  {}\n", number, line);
    }
    return 0;
}
