// Homework 07, problem 2 -- solution: File name.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o file-name exercises/07/homework/solutions/02-file-name.cpp
// Run:     ./file-name

#include <iostream>
#include <string>

int main() {
    std::string file = "holiday.photo.jpg";

    auto dot = file.rfind('.');
    std::cout << "name: " << file.substr(0, dot) << "\n";
    std::cout << "extension: " << file.substr(dot + 1) << "\n";
    return 0;
}
