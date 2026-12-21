// Homework 18, problem 1 -- solution: Counter.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o counter exercises/18/homework/solutions/01-counter.cpp
// Run:     ./counter

#include <iostream>

class Counter {
public:
    void increment() { ++value_; }
    void reset() { value_ = 0; }
    int value() const { return value_; }

private:
    int value_ = 0;
};

int main() {
    Counter visitors;
    visitors.increment();
    visitors.increment();
    std::cout << visitors.value() << "\n";
    visitors.reset();
    std::cout << visitors.value() << "\n";
    return 0;
}
