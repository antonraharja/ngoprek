// Chapter 16 example: passing a small function to an algorithm.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o lambdas exercises/16/02-lambdas.cpp
// Run:     ./lambdas

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> names = {"Keiko", "Al", "Sari", "Budiman"};

    std::ranges::sort(names, [](const std::string& a, const std::string& b) {
        return a.size() < b.size();
    });
    for (const std::string& name : names) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    std::size_t limit = 4;
    auto is_long = [limit](const std::string& name) { return name.size() > limit; };

    std::cout << std::ranges::count_if(names, is_long) << " long names\n";
    std::erase_if(names, is_long);
    std::cout << names.size() << " names left\n";
    return 0;
}
