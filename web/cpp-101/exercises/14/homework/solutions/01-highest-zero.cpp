// Homework 14, problem 1 -- solution: Highest and lowest. A wrong
// attempt that starts both at 0.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o highest-zero exercises/14/homework/solutions/01-highest-zero.cpp
// Run:     ./highest-zero

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {72, 95, 58, 88, 61};

    int highest = 0;
    int lowest = 0;
    for (int score : scores) {
        if (score > highest) {
            highest = score;
        }
        if (score < lowest) {
            lowest = score;
        }
    }
    std::cout << "highest " << highest << ", lowest " << lowest << "\n";
    return 0;
}
