// Chapter 07 example: comparing strings with == and !=.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o compare exercises/07/07-compare.cpp
// Run:     ./compare

#include <iostream>
#include <string>

int main() {
    std::string password = "dragon7";

    std::cout << std::boolalpha;
    std::cout << (password == "dragon7") << "\n";
    std::cout << (password == "Dragon7") << "\n";
    std::cout << (password == "dragon7 ") << "\n";
    std::cout << (password != "tiger") << "\n";
    return 0;
}
