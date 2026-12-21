// Chapter 15 example: a set keeps each value once.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o set exercises/15/03-set.cpp
// Run:     ./set

#include <iostream>
#include <set>
#include <string>

int main() {
    std::set<std::string> seen;
    for (const std::string name : {"Keiko", "Arif", "Keiko", "Budi"}) {
        bool is_new = seen.insert(name).second;
        std::cout << name << (is_new ? " joined" : " is already here") << "\n";
    }
    std::cout << seen.size() << " people\n";
    return 0;
}
