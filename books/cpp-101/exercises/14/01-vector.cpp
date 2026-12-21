// Chapter 14 example: creating, growing and reading a vector.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o vector exercises/14/01-vector.cpp
// Run:     ./vector

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> team = {"Keiko", "Arif"};
    team.push_back("Budi");

    std::cout << "size: " << team.size() << "\n";
    std::cout << "first: " << team[0] << ", last: " << team.back() << "\n";

    team[1] = "Sari";
    for (const std::string& name : team) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    team.pop_back();
    std::cout << "size: " << team.size() << "\n";
    return 0;
}
