// Chapter 28 example: counts the lines and words of a file.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o count exercises/28/04-count.cpp
// Run:     ./count

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " FILE\n";
        return 1;
    }
    const std::string path = argv[1];

    std::ifstream file(path);
    if (!file) {
        std::cerr << argv[0] << ": cannot open " << path << "\n";
        return 1;
    }

    int lines = 0;
    int words = 0;
    std::string line;
    while (std::getline(file, line)) {
        ++lines;
        std::istringstream in(line);
        std::string word;
        while (in >> word) {
            ++words;
        }
    }
    std::cout << lines << " lines, " << words << " words\n";
    return 0;
}
