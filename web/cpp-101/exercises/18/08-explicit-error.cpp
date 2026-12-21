// Chapter 18 example: explicit stops the hidden conversion. This file
// does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o explicit-error exercises/18/08-explicit-error.cpp
// Run:     (does not compile)

#include <iostream>

class Die {
public:
    explicit Die(int sides) : sides_(sides) {}
    int sides() const { return sides_; }

private:
    int sides_ = 6;
};

void describe(const Die& die) {
    std::cout << "a die with " << die.sides() << " sides\n";
}

int main() {
    describe(Die(6));
    describe(3);
    return 0;
}
