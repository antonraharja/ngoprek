// Chapter 21 example: using a pointer without checking for nullptr.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o null-crash exercises/21/08-null-crash.cpp
// Run:     ./null-crash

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
    std::cout << "looking for Sari" << std::endl;
    Player* player = find_player(players, "Sari");
    std::cout << player->score << std::endl;  // no check for nullptr
    std::cout << "done" << std::endl;
    return 0;
}
