// Homework 22, problem 2 -- solution: Hand over.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o hand-over exercises/22/homework/solutions/02-hand-over.cpp
// Run:     ./hand-over

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Car {
    std::string plate;
};

class Garage {
public:
    void park(std::unique_ptr<Car> car) { cars_.push_back(std::move(car)); }

    std::unique_ptr<Car> leave() {
        if (cars_.empty()) {
            return nullptr;
        }
        std::unique_ptr<Car> car = std::move(cars_.back());
        cars_.pop_back();
        return car;
    }

private:
    std::vector<std::unique_ptr<Car>> cars_;
};

int main() {
    Garage garage;
    garage.park(std::make_unique<Car>("D 1234 AB"));
    auto mine = std::make_unique<Car>("B 77 KO");
    garage.park(std::move(mine));

    while (auto car = garage.leave()) {
        std::cout << car->plate << " leaves\n";
    }
    std::cout << "empty\n";
    return 0;
}
