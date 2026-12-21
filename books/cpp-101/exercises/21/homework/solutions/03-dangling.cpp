// Homework 21, problem 3 -- solution: Dangling.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dangling exercises/21/homework/solutions/03-dangling.cpp
// Run:     ./dangling

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3};

    for (int i = 0; i < 100; ++i) {
        numbers.push_back(i);
    }

    int* first = &numbers[0];
    std::cout << numbers.size() << (first == &numbers[0] ? " same" : " moved") << "\n";
    return 0;
}
