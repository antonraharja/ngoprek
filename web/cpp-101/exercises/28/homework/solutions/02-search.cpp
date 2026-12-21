// Homework 28, problem 2 -- solution: Search.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o search exercises/28/homework/solutions/02-search.cpp
// Run:     ./search

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "usage: " << argv[0] << " TEXT FILE\n";
        return 2;
    }
    const std::string wanted = argv[1];
    std::ifstream file(argv[2]);
    if (!file) {
        std::cerr << argv[0] << ": cannot open " << argv[2] << "\n";
        return 2;
    }

    bool found = false;
    std::string line;
    for (int number = 1; std::getline(file, line); ++number) {
        if (line.find(wanted) != std::string::npos) {
            std::cout << number << ": " << line << "\n";
            found = true;
        }
    }
    return found ? 0 : 1;
}
