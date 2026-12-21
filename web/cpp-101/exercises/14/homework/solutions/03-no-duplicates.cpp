// Homework 14, problem 3 -- solution: No duplicates.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o no-duplicates exercises/14/homework/solutions/03-no-duplicates.cpp
// Run:     ./no-duplicates

#include <iostream>
#include <vector>

bool contains(const std::vector<int>& numbers, int wanted) {
    for (int number : numbers) {
        if (number == wanted) {
            return true;
        }
    }
    return false;
}

std::vector<int> without_duplicates(const std::vector<int>& numbers) {
    std::vector<int> result;
    for (int number : numbers) {
        if (!contains(result, number)) {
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
