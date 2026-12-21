// Chapter 07 example: splitting at the first dot gives the wrong
// extension, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o file-name-find exercises/07/14-file-name-find.cpp
// Run:     ./file-name-find

#include <iostream>
#include <string>

int main() {
    std::string file = "holiday.photo.jpg";

    auto dot = file.find('.');
    std::cout << "name: " << file.substr(0, dot) << "\n";
    std::cout << "extension: " << file.substr(dot + 1) << "\n";
    return 0;
}
