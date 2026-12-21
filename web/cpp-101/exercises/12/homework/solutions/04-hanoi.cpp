// Homework 12, problem 4 -- solution: Towers of Hanoi.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o hanoi exercises/12/homework/solutions/04-hanoi.cpp
// Run:     ./hanoi

#include <iostream>

void hanoi(int disks, char from, char to, char spare) {
    if (disks == 0) {
        return;
    }
    hanoi(disks - 1, from, spare, to);
    std::cout << from << " -> " << to << "\n";
    hanoi(disks - 1, spare, to, from);
}

int main() {
    hanoi(3, 'A', 'C', 'B');
    return 0;
}
