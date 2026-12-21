// Part 5 mini-project: Inventory (starter).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o inventory main.cpp inventory.cpp
// Run:     ./inventory

#include "inventory.h"

#include <iostream>
#include <string>

int main() {
    Inventory inventory;
    std::string command;

    std::cout << "Commands: add NAME QUANTITY PRICE, remove NAME QUANTITY, list, quit\n";
    while (std::cout << "> " && std::cin >> command) {
        if (command == "quit") {
            break;
        }
        // TODO: add, remove and list.
        std::cout << "Unknown command: " << command << "\n";
    }
    std::cout << inventory.items().size() << " items\n";
    return 0;
}
