// Part 6 mini-project: Text Adventure (starter).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -g -fsanitize=address,undefined -o adventure main.cpp world.cpp
// Run:     ./adventure

#include "world.h"

#include <iostream>
#include <string>

void describe(const Room& room) {
    std::cout << "\n" << room.name << "\n" << room.description << "\n";
    // TODO: show the exits and the items.
}

int main() {
    World world;
    Room& hall = world.add_room("Hall", "Dust lies on the floor. A clock has stopped at four.");
    Room& kitchen = world.add_room("Kitchen", "It smells of old soup.");
    world.connect(hall, "north", kitchen, "south");

    Room* here = &hall;
    describe(*here);

    std::string command;
    while (std::cout << "> " && std::cin >> command) {
        if (command == "quit") {
            break;
        }
        // TODO: go, take, inventory and look.
        std::cout << "I do not understand \"" << command << "\".\n";
    }
    return 0;
}
