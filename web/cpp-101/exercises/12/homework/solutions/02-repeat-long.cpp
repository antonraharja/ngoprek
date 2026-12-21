// Homework 12, problem 2 -- solution: Remove the repetition. What
// happens with a label longer than the box.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o repeat-long exercises/12/homework/solutions/02-repeat-long.cpp
// Run:     ./repeat-long

#include <format>
#include <iostream>
#include <string>

void print_button(const std::string& label) {
    std::cout << "+----------+\n";
    std::cout << std::format("|{:^10}|\n", label);
    std::cout << "+----------+\n";
}

int main() {
    print_button("OK");
    print_button("HIGH SCORES");
    return 0;
}
