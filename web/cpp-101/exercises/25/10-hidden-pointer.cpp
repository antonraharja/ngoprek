// Chapter 25 example: a class with virtual functions is a little
// larger.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o hidden-pointer exercises/25/10-hidden-pointer.cpp
// Run:     ./hidden-pointer

#include <iostream>

class Plain {
public:
    double area() const { return size_; }

private:
    double size_ = 0;
};

class WithVirtual {
public:
    virtual ~WithVirtual() = default;
    virtual double area() const { return size_; }

private:
    double size_ = 0;
};

int main() {
    std::cout << "Plain:       " << sizeof(Plain) << " bytes\n";
    std::cout << "WithVirtual: " << sizeof(WithVirtual) << " bytes\n";
    return 0;
}
