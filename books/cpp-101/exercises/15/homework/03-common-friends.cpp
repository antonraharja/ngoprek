// Homework 15, problem 3: Common friends.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o common-friends exercises/15/homework/03-common-friends.cpp
// Run:     ./common-friends

#include <iostream>
#include <set>
#include <string>

int main() {
    std::set<std::string> keiko = {"Arif", "Budi", "Sari"};
    std::set<std::string> dewi = {"Budi", "Hana", "Sari"};
    // TODO: print the friends they have in common.
    std::cout << keiko.size() << " " << dewi.size() << "\n";
    return 0;
}
