// Homework 24, problem 4: Binary search. It never finds 9 and may
// never stop.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o binary-search exercises/24/homework/04-binary-search.cpp
// Run:     ./binary-search

#include <iostream>
#include <vector>

int position_of(const std::vector<int>& sorted, int wanted) {
    int low = 0;
    int high = static_cast<int>(sorted.size()) - 1;
    while (low < high) {
        int middle = (low + high) / 2;
        if (sorted[middle] == wanted) {
            return middle;
        }
        if (sorted[middle] < wanted) {
            low = middle;
        } else {
            high = middle;
        }
    }
    return -1;
}

int main() {
    std::vector<int> numbers = {1, 3, 5, 7, 9};
    for (int wanted : {5, 1, 4, 9}) {
        std::cout << wanted << ": " << position_of(numbers, wanted) << std::endl;
    }
    return 0;
}
