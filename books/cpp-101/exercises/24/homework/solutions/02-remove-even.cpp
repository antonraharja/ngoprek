// Homework 24, problem 2 -- solution: Remove the even numbers.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o remove-even exercises/24/homework/solutions/02-remove-even.cpp
// Run:     ./remove-even

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3, 4, 4, 5};
    std::erase_if(numbers, [](int number) { return number % 2 == 0; });
    for (int number : numbers) {
        std::cout << number << " ";
    }
    std::cout << "\n";
    return 0;
}
