// Chapter 07 example: find from a starting position, rfind, and the
// value of npos.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o find-more exercises/07/09-find-more.cpp
// Run:     ./find-more

#include <iostream>
#include <string>

int main() {
    std::string path = "home/budi/notes/todo.txt";

    std::cout << "first /: " << path.find('/') << "\n";
    std::cout << "second /: " << path.find('/', 5) << "\n";
    std::cout << "last /: " << path.rfind('/') << "\n";
    std::cout << "\"budi\" at: " << path.find("budi") << "\n";
    std::cout << "no #: " << path.find('#') << "\n";
    std::cout << "npos: " << std::string::npos << "\n";
    return 0;
}
