// Homework 22, problem 2 -- solution: Hand over, a wrong attempt:
// park without std::move. This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o hand-over-no-move exercises/22/homework/solutions/02-hand-over-no-move.cpp
// Run:     ./hand-over-no-move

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
    auto mine = std::make_unique<Car>("B 77 KO");
    garage.park(mine);
    return 0;
}
