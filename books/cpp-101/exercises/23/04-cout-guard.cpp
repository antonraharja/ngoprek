// Chapter 23 example: a guard that restores the precision of
// std::cout.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cout-guard exercises/23/04-cout-guard.cpp
// Run:     ./cout-guard

#include <iostream>

class Precision {
public:
    explicit Precision(int digits) : old_(std::cout.precision(digits)) {}
    ~Precision() { std::cout.precision(old_); }

    Precision(const Precision&) = delete;
    Precision& operator=(const Precision&) = delete;

private:
    std::streamsize old_;
};

void print_price(double price) {
    Precision guard(4);
    std::cout << "price: " << price << "\n";
}

int main() {
    double pi = 3.14159265;
    std::cout << pi << "\n";
    print_price(12.3456);
    std::cout << pi << "\n";
    return 0;
}
