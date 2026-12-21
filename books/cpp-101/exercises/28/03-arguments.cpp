// Chapter 28 example: the words after the program name.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o arguments exercises/28/03-arguments.cpp
// Run:     ./arguments

#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);

    std::cout << "program: " << argv[0] << "\n";
    for (const std::string& argument : arguments) {
        std::cout << "argument: " << argument << "\n";
    }
    return 0;
}
