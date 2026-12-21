// Homework 06, problem 2 -- solution: Percent.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o percent exercises/06/homework/solutions/02-percent.cpp
// Run:     ./percent

#include <iostream>

int main() {
    int correct = 17;
    int questions = 20;

    int percent = correct * 100 / questions;

    std::cout << percent << "%\n";
    return 0;
}
