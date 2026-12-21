// Homework 21, problem 3: Dangling. Why is this wrong?
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o dangling exercises/21/homework/03-dangling.cpp
// Run:     ./dangling

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3};
    int* first = &numbers[0];

    for (int i = 0; i < 100; ++i) {
        numbers.push_back(i);
    }

    // TODO: first does not point at the first element any more. Fix
    // the program.
    std::cout << numbers.size() << (first == &numbers[0] ? " same" : " moved") << "\n";
    return 0;
}
