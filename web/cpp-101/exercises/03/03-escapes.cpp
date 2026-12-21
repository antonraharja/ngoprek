// Chapter 03 example: characters that need a backslash.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o escapes exercises/03/03-escapes.cpp
// Run:     ./escapes

#include <iostream>

int main() {
    std::cout << "She said \"run\".\n";
    std::cout << "Name:\tKeiko\n";
    std::cout << "C:\\Games\n";
    std::cout << R"(Raw strings keep \n and "quotes" as typed.)" << "\n";
    return 0;
}
