// Chapter 28 example: reading a whole file with >>, and why one bad
// line stops it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o read-words exercises/28/07-read-words.cpp
// Run:     ./read-words

#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::ifstream file("scores.txt");
    if (!file) {
        std::cerr << "cannot open scores.txt\n";
        return 1;
    }

    std::string name;
    int score = 0;
    while (file >> name >> score) {
        std::cout << name << " has " << score << "\n";
    }
    std::cout << "stopped\n";
    return 0;
}
