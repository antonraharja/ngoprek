// Chapter 23 example: copying and moving a vector.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o move exercises/23/02-move.cpp
// Run:     ./move

#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::vector<std::string> names = {"Keiko", "Arif", "Sari"};

    std::vector<std::string> copy = names;
    std::cout << "after copy: " << names.size() << " and " << copy.size() << "\n";

    std::vector<std::string> moved = std::move(names);
    std::cout << "after move: moved has " << moved.size() << "\n";

    names = {"Budi"};
    std::cout << "names was filled again: " << names.size() << "\n";
    return 0;
}
