// Chapter 18 example: creating an object without the values it needs.
// This file does not compile, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-default exercises/18/06-no-default.cpp
// Run:     (does not compile)

#include <string>
#include <utility>

class Account {
public:
    explicit Account(std::string owner) : owner_(std::move(owner)) {}

private:
    std::string owner_;
    int balance_ = 0;
};

int main() {
    Account account;
    return 0;
}
