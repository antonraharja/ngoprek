// Chapter 21 example: a growing vector moves its elements.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o grow exercises/21/11-grow.cpp
// Run:     ./grow

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers;
    const int* place = numbers.data();

    for (int i = 1; i <= 20; ++i) {
        numbers.push_back(i);
        if (numbers.data() != place) {
            std::cout << "size " << numbers.size() << ", capacity "
                      << numbers.capacity() << ": moved to a new place\n";
            place = numbers.data();
        }
    }
    return 0;
}
