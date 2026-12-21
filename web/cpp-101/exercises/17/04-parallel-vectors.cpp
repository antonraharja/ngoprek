// Chapter 17 example: two vectors that must stay in step.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o parallel-vectors exercises/17/04-parallel-vectors.cpp
// Run:     ./parallel-vectors

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> titles = {"Laskar Pelangi", "Dune", "Emma"};
    std::vector<int> pages = {529, 688, 474};

    // Sort the titles alphabetically. The pages stay where they were.
    std::ranges::sort(titles);

    for (std::size_t i = 0; i < titles.size(); ++i) {
        std::cout << titles[i] << ": " << pages[i] << " pages\n";
    }
    return 0;
}
