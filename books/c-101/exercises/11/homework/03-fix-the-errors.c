// Homework 11, problem 3. Fix the errors.
// This file does not compile. Fix it, one message at a time, until it
// compiles with no errors or warnings and prints exactly:
//   HP: 80 of 100
//   Alive: 1
// The maximum HP stays 100.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix exercises/11/homework/03-fix-the-errors.c
// Run:     .\fix.exe

#include <stdio.h>

int main(void) {
    const int MAX_HP = 100;
    int hp = 80;
    bool alive = true;

    MAX_HP = 120;
    printf("HP: %d of %d\n", HP, MAX_HP);
    printf("Alive: %d\n", alive);
    return 0;
}
