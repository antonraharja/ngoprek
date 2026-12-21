// Chapter 23 example: a guard that restores the precision of
// std::cout.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cout-guard exercises/23/04-cout-guard.cpp
// Run:     ./cout-guard

#include <iostream>

class Decimals {
public:
    explicit Decimals(int digits) : old_(std::cout.precision(digits)) {}
    ~Decimals() { std::cout.precision(old_); }

    Decimals(const Decimals&) = delete;
    Decimals& operator=(const Decimals&) = delete;

private:
    std::streamsize old_;
};

void print_price(double price) {
    Decimals guard(4);
    std::cout << "price: " << price << "\n";
}

int main() {
    double pi = 3.14159265;
    std::cout << pi << "\n";
    print_price(12.3456);
    std::cout << pi << "\n";
    return 0;
}
