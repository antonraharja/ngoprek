// Homework 10, problem 2 -- solution: Off by one.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o off-by-one exercises/10/homework/solutions/02-off-by-one.cpp
// Run:     ./off-by-one

#include <iostream>

int main() {
    int sum = 0;
    for (int i = 1; i <= 5; ++i) {
        std::cout << i << " ";
        sum += i;
    }
    std::cout << "\nsum " << sum << "\n";
    return 0;
}
