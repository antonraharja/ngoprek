// Homework 10, problem 4. This file compiles, but with two warnings.
// Fix both, so that it compiles with no warnings and prints:
//   Keiko has 95 HP
//   Accuracy: 90%
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o warnings exercises/10/homework/04-fix-the-warnings.c
// Run:     .\warnings.exe

#include <stdio.h>

int main(void) {
    printf("%s has %d HP\n", "Keiko", "95");
    printf("Accuracy: %d%\n", 90);
    return 0;
}
