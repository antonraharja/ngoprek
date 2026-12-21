// Chapter 21 example: a pointer that may point at nothing.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o optional-object exercises/21/02-optional-object.cpp
// Run:     ./optional-object

#include <iostream>
#include <string>
#include <vector>

struct Player {
    std::string name;
    int score = 0;
};

Player* find_player(std::vector<Player>& players, const std::string& name) {
    for (Player& player : players) {
        if (player.name == name) {
            return &player;
        }
    }
    return nullptr;
}

int main() {
    std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}};

    for (const std::string name : {"Arif", "Sari"}) {
        if (Player* player = find_player(players, name)) {
            player->score += 5;
            std::cout << player->name << " now has " << player->score << "\n";
        } else {
            std::cout << name << " is not playing\n";
        }
    }
    return 0;
}
