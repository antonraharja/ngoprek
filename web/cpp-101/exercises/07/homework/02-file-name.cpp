// Homework 07, problem 2: File name. Split a file name into its name
// and extension.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o file-name exercises/07/homework/02-file-name.cpp
// Run:     ./file-name

#include <iostream>
#include <string>

int main() {
    std::string file = "holiday.photo.jpg";

    // TODO: print
    //   name: holiday.photo
    //   extension: jpg
    std::cout << file << "\n";
    return 0;
}
