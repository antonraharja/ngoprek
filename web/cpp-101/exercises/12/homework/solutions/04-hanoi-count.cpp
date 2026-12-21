// Homework 12, problem 4 -- solution: Towers of Hanoi. Counting the
// moves instead of printing them.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o hanoi-count exercises/12/homework/solutions/04-hanoi-count.cpp
// Run:     ./hanoi-count

#include <iostream>

long long hanoi_moves(int disks) {
    if (disks == 0) {
        return 0;
    }
    return hanoi_moves(disks - 1) + 1 + hanoi_moves(disks - 1);
}

int main() {
    for (int disks = 1; disks <= 5; ++disks) {
        std::cout << "disks: " << disks << ", moves: " << hanoi_moves(disks) << "\n";
    }
    return 0;
}
