// Homework 19, problem 4 -- solution: Fraction.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o fraction exercises/19/homework/solutions/04-fraction.cpp
// Run:     ./fraction

#include <iostream>
#include <numeric>

class Fraction {
public:
    // The bottom must not be 0.
    Fraction(int top, int bottom) {
        int divisor = std::gcd(top, bottom);
        if (bottom < 0) {
            divisor = -divisor;
        }
        top_ = top / divisor;
        bottom_ = bottom / divisor;
    }

    int top() const { return top_; }
    int bottom() const { return bottom_; }

    bool operator==(const Fraction&) const = default;

private:
    int top_ = 0;
    int bottom_ = 1;
};

Fraction operator+(const Fraction& a, const Fraction& b) {
    return {a.top() * b.bottom() + b.top() * a.bottom(), a.bottom() * b.bottom()};
}

Fraction operator*(const Fraction& a, const Fraction& b) {
    return {a.top() * b.top(), a.bottom() * b.bottom()};
}

std::ostream& operator<<(std::ostream& out, const Fraction& value) {
    return out << value.top() << "/" << value.bottom();
}

int main() {
    Fraction half(1, 2);
    Fraction third(1, 3);
    std::cout << half + third << "\n";
    std::cout << half * Fraction(2, -3) << "\n";
    std::cout << std::boolalpha << (Fraction(2, 4) == half) << "\n";
    return 0;
}
