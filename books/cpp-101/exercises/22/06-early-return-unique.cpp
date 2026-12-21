// Chapter 22 example: the same with std::unique_ptr: the robot is
// scrapped on every path.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o early-return-unique exercises/22/06-early-return-unique.cpp
// Run:     ./early-return-unique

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

void test(int battery) {
    auto robot = std::make_unique<Robot>("R" + std::to_string(battery));
    if (battery < 20) {
        std::cout << "battery low, stop\n";
        return;  // robot is scrapped here too
    }
    std::cout << robot->name << " passes\n";
}

int main() {
    test(80);
    test(10);
    std::cout << "end of main\n";
    return 0;
}
