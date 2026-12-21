// Chapter 14 example: changing elements in a range-based for.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o change-elements exercises/14/02-change-elements.cpp
// Run:     ./change-elements

#include <iostream>
#include <vector>

void print(const std::vector<int>& numbers) {
    for (int number : numbers) {
        std::cout << number << " ";
    }
    std::cout << "\n";
}

int main() {
    std::vector<int> prices = {100, 250, 80};

    for (int price : prices) {
        price *= 2;
    }
    print(prices);

    for (int& price : prices) {
        price *= 2;
    }
    print(prices);
    return 0;
}
