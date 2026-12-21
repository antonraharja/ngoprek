// Homework 10, problem 2: Off by one. It should print 1 2 3 4 5 and
// the sum 15.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o off-by-one exercises/10/homework/02-off-by-one.cpp
// Run:     ./off-by-one

#include <iostream>

int main() {
    int sum = 0;
    for (int i = 0; i < 5; ++i) {
        std::cout << i << " ";
        sum += i;
    }
    std::cout << "\nsum " << sum << "\n";
    return 0;
}
