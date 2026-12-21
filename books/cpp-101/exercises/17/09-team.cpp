// Chapter 17 example: a struct that holds a vector of structs.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o team exercises/17/09-team.cpp
// Run:     ./team

#include <format>
#include <iostream>
#include <string>
#include <vector>

struct Player {
    std::string name;
    int score = 0;
};

struct Team {
    std::string name;
    std::vector<Player> players;
};

int total_score(const Team& team) {
    int total = 0;
    for (const Player& player : team.players) {
        total += player.score;
    }
    return total;
}

int main() {
    Team team{"Garuda", {{"Keiko", 70}, {"Arif", 95}}};
    team.players.push_back({"Sari", 82});
    team.players[0].score += 10;

    for (const Player& player : team.players) {
        std::cout << std::format("{:<6}{:>4}\n", player.name, player.score);
    }
    std::cout << std::format("{} scored {} in total\n", team.name, total_score(team));
    return 0;
}
