// Chapter 23 example: measuring a copy and a move.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cost exercises/23/03-cost.cpp
// Run:     ./cost

#include <chrono>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
    using Clock = std::chrono::steady_clock;
    using Microseconds = std::chrono::duration<double, std::micro>;

    std::vector<int> big(50'000'000, 1);

    auto start = Clock::now();
    std::vector<int> copy = big;
    Microseconds copying = Clock::now() - start;

    start = Clock::now();
    std::vector<int> moved = std::move(big);
    Microseconds moving = Clock::now() - start;

    std::cout << "copy: " << copying.count() << " microseconds\n";
    std::cout << "move: " << moving.count() << " microseconds\n";
    return copy.size() == moved.size() ? 0 : 1;
}
