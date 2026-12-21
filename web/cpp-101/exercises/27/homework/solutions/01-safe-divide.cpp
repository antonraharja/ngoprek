// Homework 27, problem 1 -- solution: Safe division.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o safe-divide exercises/27/homework/solutions/01-safe-divide.cpp
// Run:     ./safe-divide

#include <iostream>
#include <optional>

std::optional<int> divide(int a, int b) {
    if (b == 0) {
        return std::nullopt;
    }
    return a / b;
}

int main() {
    for (int b : {3, 0}) {
        if (auto result = divide(10, b)) {
            std::cout << "10 / " << b << " = " << *result << "\n";
        } else {
            std::cout << "10 / " << b << " is not possible\n";
        }
    }
    return 0;
}
