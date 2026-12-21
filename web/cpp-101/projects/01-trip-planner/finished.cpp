// Part 2 mini-project: Trip Planner (finished version).
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o trip-planner projects/01-trip-planner/finished.cpp
// Run:     ./trip-planner

#include <cmath>
#include <format>
#include <iostream>
#include <string>

int main() {
    constexpr int minutes_per_hour = 60;

    std::string destination;
    double distance_km = 0;
    double speed_kmh = 0;
    double km_per_litre = 0;
    double price_per_litre = 0;
    int people = 0;

    std::cout << "Destination: ";
    std::getline(std::cin, destination);
    std::cout << "Distance (km): ";
    std::cin >> distance_km;
    std::cout << "Average speed (km/h): ";
    std::cin >> speed_kmh;
    std::cout << "Fuel use (km per litre): ";
    std::cin >> km_per_litre;
    std::cout << "Fuel price per litre: ";
    std::cin >> price_per_litre;
    std::cout << "People: ";
    std::cin >> people;

    int total_minutes = static_cast<int>(std::round(distance_km / speed_kmh * minutes_per_hour));
    int hours = total_minutes / minutes_per_hour;
    int minutes = total_minutes % minutes_per_hour;

    double litres = distance_km / km_per_litre;
    double cost = litres * price_per_litre;
    double share = cost / people;

    std::string time_text = std::format("{} h {:02} min", hours, minutes);

    std::cout << std::format("\nTrip to {}\n", destination);
    std::cout << std::format("{:-<30}\n", "");
    std::cout << std::format("{:<16}{:>14}\n", "Driving time", time_text);
    std::cout << std::format("{:<16}{:>14.1f}\n", "Fuel (litres)", litres);
    std::cout << std::format("{:<16}{:>14.0f}\n", "Fuel cost", cost);
    std::cout << std::format("{:<16}{:>14.0f}\n", "Per person", share);
    return 0;
}
