// Homework 15, problem 3 -- solution: Common friends.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o common-friends exercises/15/homework/solutions/03-common-friends.cpp
// Run:     ./common-friends

#include <iostream>
#include <set>
#include <string>

int main() {
    std::set<std::string> keiko = {"Arif", "Budi", "Sari"};
    std::set<std::string> dewi = {"Budi", "Hana", "Sari"};

    for (const std::string& name : keiko) {
        if (dewi.contains(name)) {
            std::cout << name << "\n";
        }
    }
    return 0;
}
