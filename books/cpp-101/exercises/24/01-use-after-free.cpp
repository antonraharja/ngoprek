// Chapter 24 example: using an element after the vector has moved it.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o use-after-free exercises/24/01-use-after-free.cpp
// Run:     ./use-after-free

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3};
    int& first = numbers[0];
    numbers.push_back(4);
    std::cout << first << "\n";
    return 0;
}
