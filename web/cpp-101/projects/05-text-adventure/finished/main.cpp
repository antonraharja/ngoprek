// Part 6 mini-project: Text Adventure (finished version).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o adventure main.cpp world.cpp
// Run:     ./adventure

#include "world.h"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Player {
    Room* here = nullptr;
    std::vector<std::string> bag;
};

void describe(const Room& room) {
    std::cout << "\n" << room.name << "\n" << room.description << "\n";
    std::cout << "Exits:";
    for (const auto& [direction, target] : room.exits) {
        std::cout << " " << direction;
    }
    std::cout << "\n";
    for (const std::string& item : room.items) {
        std::cout << "There is a " << item << " here.\n";
    }
}

bool has(const Player& player, const std::string& item) {
    return std::ranges::find(player.bag, item) != player.bag.end();
}

void go(Player& player, const std::string& direction) {
    auto exit = player.here->exits.find(direction);
    if (exit == player.here->exits.end()) {
        std::cout << "There is no way " << direction << ".\n";
        return;
    }
    if (exit->second->name == "Vault" && !has(player, "key")) {
        std::cout << "The door is locked.\n";
        return;
    }
    player.here = exit->second;
    describe(*player.here);
}

void take(Player& player, const std::string& name) {
    auto item = std::ranges::find(player.here->items, name);
    if (item == player.here->items.end()) {
        std::cout << "There is no " << name << " here.\n";
        return;
    }
    player.bag.push_back(*item);
    player.here->items.erase(item);
    std::cout << "You take the " << name << ".\n";
}

int main() {
    World world;
    Room& hall = world.add_room("Hall", "Dust lies on the floor. A clock has stopped at four.");
    Room& kitchen = world.add_room("Kitchen", "It smells of old soup.");
    Room& garden = world.add_room("Garden", "The grass is as high as your knees.");
    Room& vault = world.add_room("Vault", "Gold everywhere.");
    world.connect(hall, "north", kitchen, "south");
    world.connect(kitchen, "east", garden, "west");
    world.connect(hall, "down", vault, "up");
    garden.items.push_back("key");
    kitchen.items.push_back("spoon");

    Player player{&hall, {}};
    describe(*player.here);

    std::string command;
    while (player.here != &vault && std::cout << "> " && std::cin >> command) {
        std::string word;
        if (command == "quit") {
            break;
        } else if (command == "look") {
            describe(*player.here);
        } else if (command == "go" && std::cin >> word) {
            go(player, word);
        } else if (command == "take" && std::cin >> word) {
            take(player, word);
        } else if (command == "bag") {
            for (const std::string& item : player.bag) {
                std::cout << item << "\n";
            }
            std::cout << player.bag.size() << (player.bag.size() == 1 ? " item\n" : " items\n");
        } else {
            std::cout << "I do not understand \"" << command << "\".\n";
        }
    }
    if (!std::cin) {
        std::cout << "\n";  // Ctrl + D: end the "> " line
    }
    if (player.here == &vault) {
        std::cout << "You win.\n";
    }
    return 0;
}
