// Chapter 14 example: a vector parameter by value, by reference, and
// by const reference.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o copy-or-share exercises/14/10-copy-or-share.cpp
// Run:     ./copy-or-share

#include <iostream>
#include <vector>

void add_copy(std::vector<int> numbers) {
    numbers.push_back(99);
    std::cout << "inside add_copy: " << numbers.size() << " elements\n";
}

void add(std::vector<int>& numbers) {
    numbers.push_back(99);
}

int total(const std::vector<int>& numbers) {
    int sum = 0;
    for (int number : numbers) {
        sum += number;
    }
    return sum;
}

std::vector<int> squares(int count) {
    std::vector<int> result;
    for (int i = 1; i <= count; ++i) {
        result.push_back(i * i);
    }
    return result;
}

int main() {
    std::vector<int> numbers = {1, 2, 3};
    add_copy(numbers);
    std::cout << "after add_copy: " << numbers.size() << " elements\n";
    add(numbers);
    std::cout << "after add: " << numbers.size() << " elements, total " << total(numbers) << "\n";

    for (int square : squares(5)) {
        std::cout << square << " ";
    }
    std::cout << "\n";
    return 0;
}
