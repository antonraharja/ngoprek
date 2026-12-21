// Chapter 18 example: a struct cannot protect its data.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o open-account exercises/18/04-open-account.cpp
// Run:     ./open-account

#include <iostream>
#include <string>

struct Account {
    std::string owner;
    int balance = 0;
};

bool withdraw(Account& account, int amount) {
    if (amount <= 0 || amount > account.balance) {
        return false;
    }
    account.balance -= amount;
    return true;
}

int main() {
    Account account{"Keiko", 100};
    withdraw(account, 250);  // refused, as it should be

    account.balance -= 250;  // nothing stops this line
    std::cout << account.owner << " has " << account.balance << "\n";
    return 0;
}
