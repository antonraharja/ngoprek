// Chapter 15 example: a map whose values are vectors.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o map-of-vectors exercises/15/11-map-of-vectors.cpp
// Run:     ./map-of-vectors

#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    std::map<std::string, std::vector<std::string>> by_class;
    by_class["10A"].push_back("Keiko");
    by_class["10B"].push_back("Arif");
    by_class["10A"].push_back("Budi");

    for (const auto& [name, students] : by_class) {
        std::cout << name << ":";
        for (const std::string& student : students) {
            std::cout << " " << student;
        }
        std::cout << "\n";
    }
    return 0;
}
