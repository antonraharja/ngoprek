// Homework 21, problem 4: Timer.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o timer exercises/21/homework/04-timer.cpp
// Run:     ./timer

#include <chrono>
#include <iostream>

// TODO: a class Timer that remembers the time when it is created and
// prints the time that has passed when it is destroyed. The time is a
// std::chrono::steady_clock::time_point, the type that now() returns.

int main() {
    auto start = std::chrono::steady_clock::now();
    long long sum = 0;
    for (int i = 0; i < 100'000'000; ++i) {
        sum += i % 7;
    }
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> passed = end - start;
    std::cout << sum << ", " << passed.count() << " ms\n";
    return 0;
}
