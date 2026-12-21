// Chapter 18 example: a constructor without explicit.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o implicit exercises/18/07-implicit.cpp
// Run:     ./implicit

#include <iostream>

class Die {
public:
    Die(int sides) : sides_(sides) {}  // no explicit
    int sides() const { return sides_; }

private:
    int sides_ = 6;
};

void describe(const Die& die) {
    std::cout << "a die with " << die.sides() << " sides\n";
}

int main() {
    Die normal(6);
    describe(normal);
    describe(3);  // meant "three dice"? This makes a die with 3 sides.
    return 0;
}
