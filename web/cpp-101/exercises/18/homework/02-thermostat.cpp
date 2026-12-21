// Homework 18, problem 2: Thermostat.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o thermostat exercises/18/homework/02-thermostat.cpp
// Run:     ./thermostat

#include <iostream>

// TODO: turn this struct into a class that keeps the temperature
// between 10 and 30.
struct Thermostat {
    double temperature = 20;
};

int main() {
    Thermostat room;
    room.temperature = 500;
    std::cout << room.temperature << "\n";
    return 0;
}
