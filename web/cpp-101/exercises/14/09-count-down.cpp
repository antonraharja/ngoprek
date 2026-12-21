// Chapter 14 example: counting down with an unsigned index. It
// compiles with a warning, on purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o count-down exercises/14/09-count-down.cpp
// Run:     ./count-down

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers = {1, 2, 3};
    for (std::size_t i = numbers.size() - 1; i >= 0; --i) {
        std::cout << numbers[i] << " ";
    }
    std::cout << "\n";
    return 0;
}
