// Chapter 18 example: calling a function that is not const. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o const-error exercises/18/05-const-error.cpp
// Run:     ./const-error

#include <iostream>

class Counter {
public:
    void add() { ++value_; }
    int value() { return value_; }  // const is missing

private:
    int value_ = 0;
};

void report(const Counter& counter) {
    std::cout << counter.value() << "\n";
}

int main() {
    Counter counter;
    counter.add();
    report(counter);
    return 0;
}
