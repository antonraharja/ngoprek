// Chapter 27 example: a throw leaves every function on the way, and
// destroys its objects.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o unwinding exercises/27/07-unwinding.cpp
// Run:     ./unwinding

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

// Prints when it is created and when it is destroyed.
class Guard {
public:
    explicit Guard(std::string name) : name_(std::move(name)) {
        std::cout << "enter " << name_ << "\n";
    }
    ~Guard() { std::cout << "leave " << name_ << "\n"; }

private:
    std::string name_;
};

void inner() {
    Guard guard("inner");
    throw std::runtime_error("something failed in inner");
    std::cout << "end of inner\n";
}

void middle() {
    Guard guard("middle");
    inner();
    std::cout << "end of middle\n";
}

int main() {
    try {
        Guard guard("try block");
        middle();
    } catch (const std::runtime_error& error) {
        std::cout << "caught: " << error.what() << "\n";
    }
    return 0;
}
