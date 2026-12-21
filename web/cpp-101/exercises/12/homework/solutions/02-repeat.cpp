// Homework 12, problem 2 -- solution: Remove the repetition.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o repeat exercises/12/homework/solutions/02-repeat.cpp
// Run:     ./repeat

#include <format>
#include <iostream>
#include <string>

void print_button(const std::string& label) {
    std::cout << "+----------+\n";
    std::cout << std::format("|{:^10}|\n", label);
    std::cout << "+----------+\n";
}

int main() {
    print_button("START");
    print_button("OPTIONS");
    print_button("QUIT");
    return 0;
}
