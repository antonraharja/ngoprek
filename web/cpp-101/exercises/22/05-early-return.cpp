// Chapter 22 example: new and delete, and a return that skips the
// delete.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o early-return exercises/22/05-early-return.cpp
// Run:     ./early-return

#include <iostream>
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
    Robot* robot = new Robot("R" + std::to_string(battery));
    if (battery < 20) {
        std::cout << "battery low, stop\n";
        return;  // the delete below never runs
    }
    std::cout << robot->name << " passes\n";
    delete robot;
}

int main() {
    test(80);
    test(10);
    std::cout << "end of main\n";
    return 0;
}
