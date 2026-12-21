// Homework 12, problem 4 -- solution: Towers of Hanoi. A wrong
// attempt without a stopping case. It compiles with a warning, on
// purpose.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o hanoi-no-stop exercises/12/homework/solutions/04-hanoi-no-stop.cpp
// Run:     ./hanoi-no-stop

#include <iostream>

void hanoi(int disks, char from, char to, char spare) {
    hanoi(disks - 1, from, spare, to);
    std::cout << from << " -> " << to << "\n";
    hanoi(disks - 1, spare, to, from);
}

int main() {
    hanoi(3, 'A', 'C', 'B');
    return 0;
}
