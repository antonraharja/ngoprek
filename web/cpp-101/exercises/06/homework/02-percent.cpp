// Homework 06, problem 2: Percent. The result should be 85, but it is
// 0.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o percent exercises/06/homework/02-percent.cpp
// Run:     ./percent

#include <iostream>

int main() {
    int correct = 17;
    int questions = 20;

    int percent = correct / questions * 100;

    std::cout << percent << "%\n";
    return 0;
}
