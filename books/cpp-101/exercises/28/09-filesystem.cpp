// Chapter 28 example: asking about files and folders.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o filesystem exercises/28/09-filesystem.cpp
// Run:     ./filesystem

#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    for (const std::string& argument : arguments) {
        const std::filesystem::path path = argument;
        if (!std::filesystem::exists(path)) {
            std::cout << argument << ": does not exist\n";
        } else if (std::filesystem::is_directory(path)) {
            std::cout << argument << ": a folder\n";
        } else {
            std::cout << argument << ": a file of " << std::filesystem::file_size(path)
                      << " bytes\n";
        }
    }
    return 0;
}
