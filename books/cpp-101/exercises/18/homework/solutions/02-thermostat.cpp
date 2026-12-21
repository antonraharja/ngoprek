// Homework 18, problem 2 -- solution: Thermostat.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o thermostat exercises/18/homework/solutions/02-thermostat.cpp
// Run:     ./thermostat

#include <algorithm>
#include <iostream>

class Thermostat {
public:
    void set(double temperature) {
        temperature_ = std::clamp(temperature, lowest, highest);
    }
    double temperature() const { return temperature_; }

private:
    static constexpr double lowest = 10;
    static constexpr double highest = 30;
    double temperature_ = 20;
};

int main() {
    Thermostat room;
    room.set(24.5);
    std::cout << room.temperature() << "\n";
    room.set(500);
    std::cout << room.temperature() << "\n";
    return 0;
}
