// Homework 28, problem 3 -- solution: Notes, a wrong attempt: the
// file is opened without std::ios::app.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o notes-wrong exercises/28/homework/solutions/03-notes-wrong.cpp
// Run:     ./notes-wrong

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

    std::ofstream file(path);
    file << argv[1] << "\n";
    file.close();
    if (!file) {
        std::cerr << argv[0] << ": cannot write " << path << "\n";
        return 1;
    }
    return 0;
}
