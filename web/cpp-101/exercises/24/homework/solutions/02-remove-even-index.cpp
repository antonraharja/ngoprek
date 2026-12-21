// Homework 24, problem 2 -- solution: Remove the even numbers, with a
// loop that moves on only when nothing was erased.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o remove-even-index exercises/24/homework/solutions/02-remove-even-index.cpp
// Run:     ./remove-even-index

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 4, 5};
    std::size_t i = 0;
    while (i < numbers.size()) {
        if (numbers[i] % 2 == 0) {
            numbers.erase(numbers.begin() + static_cast<std::ptrdiff_t>(i));
        } else {
            ++i;  // only move on when nothing was erased
        }
    }
    for (int number : numbers) {
        std::cout << number << " ";
    }
    std::cout << "\n";
    return 0;
}
