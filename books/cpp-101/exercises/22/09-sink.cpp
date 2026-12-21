// Chapter 22 example: handing an object to a function, and reset.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sink exercises/22/09-sink.cpp
// Run:     ./sink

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

void recycle(std::unique_ptr<Robot> robot) {
    std::cout << "recycling " << robot->name << "\n";
}  // robot is the owner here, so the robot ends here

int main() {
    auto first = std::make_unique<Robot>("R1");
    recycle(std::move(first));
    std::cout << "back in main\n";

    auto second = std::make_unique<Robot>("R2");
    second.reset();  // destroy it now
    std::cout << "second is empty: " << std::boolalpha << (second == nullptr) << "\n";

    second = std::make_unique<Robot>("R3");
    std::cout << "end of main\n";
    return 0;
}
