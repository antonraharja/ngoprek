// Chapter 23 example: the compiler's copy copies each member.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o copy exercises/23/05-copy.cpp
// Run:     ./copy

#include <iostream>
#include <string>
#include <vector>

struct Team {
    std::string name;
    std::vector<std::string> members;
};

int main() {
    Team red{"Red", {"Keiko", "Arif"}};
    Team blue = red;  // a copy of each member
    blue.name = "Blue";
    blue.members.push_back("Sari");

    std::cout << red.name << ": " << red.members.size() << " members\n";
    std::cout << blue.name << ": " << blue.members.size() << " members\n";
    return 0;
}
