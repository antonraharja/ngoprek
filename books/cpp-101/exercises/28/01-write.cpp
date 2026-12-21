// Chapter 28 example: writing lines to a file.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o write exercises/28/01-write.cpp
// Run:     ./write

#include <fstream>
#include <iostream>

int main() {
    std::ofstream file("scores.txt");
    if (!file) {
        std::cerr << "cannot write scores.txt\n";
        return 1;
    }
    file << "Keiko 88\n";
    file << "Arif 79\n";
    std::cout << "saved\n";
    return 0;
}
