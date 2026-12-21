// Homework 28, problem 3 -- solution: Notes.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o notes exercises/28/homework/solutions/03-notes.cpp
// Run:     ./notes

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    const std::string path = "notes.txt";

    if (argc == 1) {
        std::ifstream file(path);
        std::string line;
        while (std::getline(file, line)) {
            std::cout << "- " << line << "\n";
        }
        return 0;
    }
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " [\"TEXT\"]\n";
        return 1;
    }

    std::ofstream file(path, std::ios::app);
    file << argv[1] << "\n";
    file.close();
    if (!file) {
        std::cerr << argv[0] << ": cannot write " << path << "\n";
        return 1;
    }
    return 0;
}
