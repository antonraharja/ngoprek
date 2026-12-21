// Part 2 mini-project: Trip Planner (starter).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o trip-planner projects/01-trip-planner/starter.cpp
// Run:     ./trip-planner

#include <format>
#include <iostream>
#include <string>

int main() {
    std::string destination;

    std::cout << "Destination: ";
    std::getline(std::cin, destination);

    // TODO: read the distance, the speed, the fuel use, the fuel price
    // and the number of people.

    // TODO: work out the driving time, the fuel and the costs.

    // TODO: print the plan.
    std::cout << std::format("Trip to {}\n", destination);
    return 0;
}
