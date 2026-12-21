// Chapter 18 example: a class that protects its data.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o account exercises/18/01-account.cpp
// Run:     ./account

#include <iostream>
#include <string>
#include <utility>

class Account {
public:
    explicit Account(std::string owner) : owner_(std::move(owner)) {}

    bool deposit(int amount) {
        if (amount <= 0) {
            return false;
        }
        balance_ += amount;
        return true;
    }

    bool withdraw(int amount) {
        if (amount <= 0 || amount > balance_) {
            return false;
        }
        balance_ -= amount;
        return true;
    }

    int balance() const { return balance_; }
    const std::string& owner() const { return owner_; }

private:
    std::string owner_;
    int balance_ = 0;
};

int main() {
    Account account("Keiko");
    account.deposit(100);

    if (!account.withdraw(250)) {
        std::cout << "Not enough money.\n";
    }
    account.withdraw(30);
    std::cout << account.owner() << " has " << account.balance() << "\n";
    return 0;
}
