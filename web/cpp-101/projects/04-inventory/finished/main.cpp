// Part 5 mini-project: Inventory (finished version).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o inventory main.cpp inventory.cpp
// Run:     ./inventory

#include "inventory.h"

#include <format>
#include <iostream>
#include <limits>
#include <string>

void skip_line() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void add(Inventory& inventory) {
    std::string name;
    int quantity = 0;
    long long price = 0;
    if (!(std::cin >> name >> quantity >> price)) {
        skip_line();
        std::cout << "Usage: add NAME QUANTITY PRICE\n";
    } else if (!inventory.add(name, quantity, price)) {
        std::cout << "The quantity must be above 0 and the price not below 0.\n";
    }
}

void remove(Inventory& inventory) {
    std::string name;
    int quantity = 0;
    if (!(std::cin >> name >> quantity)) {
        skip_line();
        std::cout << "Usage: remove NAME QUANTITY\n";
    } else if (!inventory.remove(name, quantity)) {
        std::cout << std::format("Cannot remove {} x {}.\n", quantity, name);
    }
}

void list(const Inventory& inventory) {
    std::cout << std::format("{:<12}{:>6}{:>10}{:>12}\n", "Item", "Qty", "Price", "Value");
    for (const Item& item : inventory.items()) {
        std::cout << std::format("{:<12}{:>6}{:>10}{:>12}\n", item.name, item.quantity,
                                 item.price, item.quantity * item.price);
    }
    std::cout << std::format("{:<12}{:>28}\n", "Total", inventory.total_value());
}

int main() {
    Inventory inventory;
    std::string command;

    std::cout << "Commands: add NAME QUANTITY PRICE, remove NAME QUANTITY, list, quit\n";
    while (std::cout << "> " && std::cin >> command) {
        if (command == "quit") {
            break;
        } else if (command == "add") {
            add(inventory);
        } else if (command == "remove") {
            remove(inventory);
        } else if (command == "list") {
            list(inventory);
        } else {
            std::cout << "Unknown command: " << command << "\n";
            skip_line();
        }
    }
    return 0;
}
