// Chapter 28 example: what happens when a file cannot be opened for
// writing.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o open-fail exercises/28/06-open-fail.cpp
// Run:     ./open-fail

#include <fstream>
#include <iostream>

int main() {
    std::ofstream file("no-such-folder/scores.txt");
    if (!file) {
        std::cerr << "cannot write no-such-folder/scores.txt\n";
        return 1;
    }
    file << "Keiko 88\n";
    return 0;
}
