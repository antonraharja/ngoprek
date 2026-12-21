// Chapter 12 example: overloads and a default argument.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o overloads exercises/12/03-overloads.cpp
// Run:     ./overloads

#include <iostream>
#include <string>

int larger(int a, int b) {
    return a > b ? a : b;
}

std::string larger(const std::string& a, const std::string& b) {
    return a.size() > b.size() ? a : b;
}

void cheer(const std::string& name, int times = 2) {
    for (int i = 0; i < times; ++i) {
        std::cout << "Go " << name << "! ";
    }
    std::cout << "\n";
}

int main() {
    std::cout << larger(4, 9) << "\n";
    std::cout << larger("pear", "banana") << "\n";
    cheer("Arif");
    cheer("Keiko", 3);
    return 0;
}
