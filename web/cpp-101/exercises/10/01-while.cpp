// Chapter 10 example: a while loop that counts down.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o while exercises/10/01-while.cpp
// Run:     ./while

#include <iostream>

int main() {
    int count = 3;
    while (count > 0) {
        std::cout << count << "\n";
        --count;
    }
    std::cout << "Lift off\n";
    return 0;
}
