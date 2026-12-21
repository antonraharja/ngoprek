// Chapter 14 example: how a vector grows: size and capacity.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o capacity exercises/14/07-capacity.cpp
// Run:     ./capacity

#include <iostream>
#include <vector>

int main() {
    std::vector<int> numbers;
    std::size_t last_capacity = numbers.capacity();
    std::cout << "size 0, capacity " << last_capacity << "\n";
    for (int i = 1; i <= 20; ++i) {
        numbers.push_back(i);
        if (numbers.capacity() != last_capacity) {
            last_capacity = numbers.capacity();
            std::cout << "size " << numbers.size() << ", capacity " << last_capacity << "\n";
        }
    }
    return 0;
}
