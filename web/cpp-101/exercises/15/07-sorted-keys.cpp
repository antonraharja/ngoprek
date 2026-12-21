// Chapter 15 example: a map sorts its keys: numbers by value, text
// letter by letter.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sorted-keys exercises/15/07-sorted-keys.cpp
// Run:     ./sorted-keys

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<int, std::string> finish = {{3, "Budi"}, {1, "Keiko"}, {10, "Sari"}, {2, "Arif"}};
    for (const auto& [place, name] : finish) {
        std::cout << place << ". " << name << "\n";
    }

    std::map<std::string, int> codes = {{"10", 1}, {"9", 2}, {"apple", 3}, {"Zebra", 4}, {"banana", 5}};
    for (const auto& [text, value] : codes) {
        std::cout << text << " ";
    }
    std::cout << "\n";
    return 0;
}
