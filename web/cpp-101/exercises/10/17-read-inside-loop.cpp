// Chapter 10 example: the read inside the loop instead of in the
// condition. It compiles without a warning, but counts one number too
// many.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o read-inside-loop exercises/10/17-read-inside-loop.cpp
// Run:     ./read-inside-loop

#include <iostream>

int main() {
    int count = 0;
    int sum = 0;
    int number = 0;

    std::cout << "Numbers, then Ctrl+D:\n";
    while (std::cin) {
        std::cin >> number;
        sum += number;
        ++count;
    }
    std::cout << "Count: " << count << ", sum: " << sum << "\n";
    return 0;
}
