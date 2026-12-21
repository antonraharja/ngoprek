// Homework 24, problem 4 -- solution: Binary search, half a fix: it
// stops, but misses the last element.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o binary-search-half exercises/24/homework/solutions/04-binary-search-half.cpp
// Run:     ./binary-search-half

#include <iostream>
#include <vector>

int position_of(const std::vector<int>& sorted, int wanted) {
    int low = 0;
    int high = static_cast<int>(sorted.size()) - 1;
    while (low < high) {  // still the old condition
        int middle = (low + high) / 2;
        if (sorted[middle] == wanted) {
            return middle;
        }
        if (sorted[middle] < wanted) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

int main() {
    std::vector<int> numbers = {1, 3, 5, 7, 9};
    for (int wanted : {5, 1, 4, 9}) {
        std::cout << wanted << ": " << position_of(numbers, wanted) << "\n";
    }
    return 0;
}
