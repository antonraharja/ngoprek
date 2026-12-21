// Chapter 22 example: std::unique_ptr owns an object on the heap.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o unique exercises/22/01-unique.cpp
// Run:     ./unique

#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Robot {
    std::string name;

    explicit Robot(std::string robot_name) : name(std::move(robot_name)) {
        std::cout << "build " << name << "\n";
    }
    ~Robot() { std::cout << "scrap " << name << "\n"; }
};

std::unique_ptr<Robot> make_robot(bool wanted) {
    if (!wanted) {
        return nullptr;
    }
    return std::make_unique<Robot>("R1");
}

int main() {
    std::unique_ptr<Robot> first = make_robot(true);
    std::cout << first->name << " is ready\n";

    std::unique_ptr<Robot> second = std::move(first);
    std::cout << "first is empty: " << std::boolalpha << (first == nullptr) << "\n";
    std::cout << second->name << " has a new owner\n";
    return 0;
}
