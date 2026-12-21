// Homework 21, problem 4 -- solution: Timer.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o timer exercises/21/homework/solutions/04-timer.cpp
// Run:     ./timer

#include <chrono>
#include <iostream>
#include <string>
#include <utility>

class Timer {
public:
    explicit Timer(std::string label) : label_(std::move(label)) {}

    ~Timer() {
        std::chrono::duration<double, std::milli> passed =
            std::chrono::steady_clock::now() - start_;
        std::cout << label_ << ": " << passed.count() << " ms\n";
    }

private:
    std::string label_;
    std::chrono::steady_clock::time_point start_ = std::chrono::steady_clock::now();
};

int main() {
    Timer timer("sum");
    long long sum = 0;
    for (int i = 0; i < 100'000'000; ++i) {
        sum += i % 7;
    }
    std::cout << sum << "\n";
    return 0;
}
