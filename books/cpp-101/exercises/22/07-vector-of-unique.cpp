// Chapter 22 example: a vector that owns its objects through
// unique_ptrs.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o vector-of-unique exercises/22/07-vector-of-unique.cpp
// Run:     ./vector-of-unique

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Robot {
    std::string name;

    explicit Robot(std::string robot_name) : name(std::move(robot_name)) {
        std::cout << "build " << name << "\n";
    }
    ~Robot() { std::cout << "scrap " << name << "\n"; }
};

int main() {
    std::vector<std::unique_ptr<Robot>> robots;
    for (const std::string name : {"R1", "R2", "R3"}) {
        robots.push_back(std::make_unique<Robot>(name));
    }

    for (const auto& robot : robots) {
        std::cout << robot->name << " reports\n";
    }

    robots.erase(robots.begin() + 1);
    std::cout << robots.size() << " robots left\n";
    return 0;
}
