// Homework 14, problem 1 -- solution: Highest and lowest.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o highest exercises/14/homework/solutions/01-highest.cpp
// Run:     ./highest

#include <iostream>
#include <vector>

int main() {
    std::vector<int> scores = {72, 95, 58, 88, 61};

    int highest = scores[0];
    int lowest = scores[0];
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
