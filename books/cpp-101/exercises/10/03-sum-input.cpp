// Chapter 10 example: reading numbers until the input ends.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o sum-input exercises/10/03-sum-input.cpp
// Run:     ./sum-input

#include <iostream>

int main() {
    int sum = 0;
    int number = 0;

    std::cout << "Numbers, then Ctrl+D:\n";
    while (std::cin >> number) {
        sum += number;
    }
    std::cout << "Sum: " << sum << "\n";
    return 0;
}
