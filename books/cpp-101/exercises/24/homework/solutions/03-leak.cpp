// Homework 24, problem 3 -- solution: Leak.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o leak exercises/24/homework/solutions/03-leak.cpp
// Run:     ./leak

#include <iostream>
#include <string>

std::string make_name(int number) {
    return "a fairly long name, number " + std::to_string(number);
}

int main() {
    std::size_t total = 0;
    for (int i = 0; i < 3; ++i) {
        total += make_name(i).size();
    }
    std::cout << total << "\n";
    return 0;
}
