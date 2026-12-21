// Chapter 17 example: sorting structs by a member.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sort-structs exercises/17/03-sort-structs.cpp
// Run:     ./sort-structs

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct Player {
    std::string name;
    int score = 0;
};

int main() {
    std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}, {"Sari", 82}};

    std::ranges::sort(players, {}, &Player::name);
    for (const auto& [name, score] : players) {
        std::cout << name << " ";
    }
    std::cout << "\n";

    std::ranges::sort(players, std::ranges::greater(), &Player::score);
    for (const auto& [name, score] : players) {
        std::cout << name << " " << score << "\n";
    }
    return 0;
}
