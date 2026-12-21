// Homework 25, problem 2: The wrong function. It should print "half
// price: 50".
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o missing-override exercises/25/homework/02-missing-override.cpp
// Run:     ./missing-override

#include <iostream>

class Discount {
public:
    virtual ~Discount() = default;
    virtual double apply(double price) const { return price; }
};

class HalfPrice : public Discount {
public:
    double apply(double price) { return price / 2; }
};

void show(const Discount& discount) {
    std::cout << "half price: " << discount.apply(100) << "\n";
}

int main() {
    show(HalfPrice{});
    return 0;
}
