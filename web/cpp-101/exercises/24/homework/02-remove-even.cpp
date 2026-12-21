// Homework 24, problem 2: Remove the even numbers. It should print 1
// 3 5.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o remove-even exercises/24/homework/02-remove-even.cpp
// Run:     ./remove-even

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 4, 5};
    for (std::size_t i = 0; i < numbers.size(); ++i) {
        if (numbers[i] % 2 == 0) {
            numbers.erase(numbers.begin() + static_cast<std::ptrdiff_t>(i));
        }
    }
    for (int number : numbers) {
        std::cout << number << " ";
    }
    std::cout << "\n";
    return 0;
}
