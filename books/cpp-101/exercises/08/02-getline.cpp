// Chapter 08 example: reading a whole line, also after a number.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o getline exercises/08/02-getline.cpp
// Run:     ./getline

#include <iostream>
#include <string>

int main() {
    int year = 0;
    std::string title;

    std::cout << "Year: ";
    std::cin >> year;
    std::cout << "Title: ";
    std::getline(std::cin >> std::ws, title);

    std::cout << title << " (" << year << ")\n";
    return 0;
}
