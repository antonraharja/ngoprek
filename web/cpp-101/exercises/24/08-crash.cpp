// Chapter 24 example: a crash to look at with bt in gdb.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o crash exercises/24/08-crash.cpp
// Run:     ./crash

#include <iostream>
#include <string>
#include <vector>

struct Player {
    std::string name;
    int score = 0;
};

const Player* find_player(const std::vector<Player>& players, const std::string& name) {
    for (const Player& player : players) {
        if (player.name == name) {
            return &player;
        }
    }
    return nullptr;
}

void print_score(const Player* player) {
    std::cout << player->score << " points for " << player->name << std::endl;
}

int main() {
    std::vector<Player> players = {{"Keiko", 70}, {"Arif", 95}};
    print_score(find_player(players, "Arif"));
    print_score(find_player(players, "Sari"));
    return 0;
}
