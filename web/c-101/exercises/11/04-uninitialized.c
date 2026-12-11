// Chapter 11 example: a variable used before it has a value.
// This file compiles with a warning on purpose. Read the warning,
// then fix the file by giving score a starting value of 0.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o uninit exercises/11/04-uninitialized.c
// Run:     .\uninit.exe

#include <stdio.h>

int main(void) {
    int score;

    printf("Score: %d\n", score);
    return 0;
}
