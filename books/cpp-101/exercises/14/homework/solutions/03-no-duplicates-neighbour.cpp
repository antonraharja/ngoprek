// Homework 14, problem 3 -- solution: No duplicates. A wrong attempt
// that only compares with the previous value.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-duplicates-neighbour exercises/14/homework/solutions/03-no-duplicates-neighbour.cpp
// Run:     ./no-duplicates-neighbour

#include <iostream>
#include <vector>

std::vector<int> without_duplicates(const std::vector<int>& numbers) {
    std::vector<int> result;
    for (int number : numbers) {
        if (result.empty() || result.back() != number) {
            result.push_back(number);
        }
    }
    return result;
}

int main() {
    std::vector<int> numbers = {4, 7, 4, 1, 7, 7, 9};
    for (int number : without_duplicates(numbers)) {
        std::cout << number << " ";
    }
    std::cout << "\n";
    return 0;
}
