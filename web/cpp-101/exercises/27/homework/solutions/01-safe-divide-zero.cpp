// Homework 27, problem 1 -- solution: Safe division: a result of 0 is
// still a result.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o safe-divide-zero exercises/27/homework/solutions/01-safe-divide-zero.cpp
// Run:     ./safe-divide-zero

#include <iostream>
#include <optional>

std::optional<int> divide(int a, int b) {
    if (b == 0) {
        return std::nullopt;
    }
    return a / b;
}

int main() {
    if (auto result = divide(0, 5)) {
        std::cout << "0 / 5 has a result: " << *result << "\n";
    }
    if (divide(0, 5) == 0) {
        std::cout << "compared with 0: equal\n";
    }
    if (divide(5, 0) != 0) {
        std::cout << "5 / 0 is not equal to 0\n";
    }
    return 0;
}
