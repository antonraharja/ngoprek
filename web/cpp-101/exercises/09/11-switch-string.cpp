// Chapter 09 example: switch does not work on a std::string. This
// file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o switch-string exercises/09/11-switch-string.cpp
// Run:     (does not compile)

#include <iostream>
#include <string>

int main() {
    std::string command = "go";

    switch (command) {
    case "go":
        std::cout << "walking\n";
        break;
    default:
        std::cout << "unknown command\n";
        break;
    }
    return 0;
}
