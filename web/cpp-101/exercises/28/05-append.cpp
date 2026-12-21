// Chapter 28 example: adding to the end of a file.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o append exercises/28/05-append.cpp
// Run:     ./append

#include <fstream>
#include <iostream>

int main() {
    std::ofstream file("log.txt", std::ios::app);
    if (!file) {
        std::cerr << "cannot write log.txt\n";
        return 1;
    }
    file << "the program ran\n";
    std::cout << "added a line to log.txt\n";
    return 0;
}
