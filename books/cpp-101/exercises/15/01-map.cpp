// Chapter 15 example: a map from names to phone numbers.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o map exercises/15/01-map.cpp
// Run:     ./map

#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<std::string, std::string> phones = {
        {"Keiko", "0812-555-010"},
        {"Arif", "0812-555-020"},
    };
    phones["Budi"] = "0812-555-030";
    phones["Arif"] = "0812-555-099";

    for (const auto& [name, number] : phones) {
        std::cout << name << ": " << number << "\n";
    }

    if (phones.contains("Sari")) {
        std::cout << phones.at("Sari") << "\n";
    } else {
        std::cout << "no number for Sari\n";
    }

    phones.erase("Budi");
    std::cout << phones.size() << " entries\n";
    return 0;
}
