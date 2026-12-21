// Chapter 28 example: reading a file line by line.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o read exercises/28/02-read.cpp
// Run:     ./read

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ifstream file("scores.txt");
    if (!file) {
        std::cerr << "cannot open scores.txt\n";
        return 1;
    }

    std::string line;
    int line_number = 0;
    while (std::getline(file, line)) {
        ++line_number;
        std::istringstream fields(line);
        std::string name;
        int score = 0;
        if (fields >> name >> score) {
            std::cout << name << " has " << score << "\n";
        } else {
            std::cerr << "scores.txt:" << line_number << ": expected NAME SCORE\n";
        }
    }
    return 0;
}
