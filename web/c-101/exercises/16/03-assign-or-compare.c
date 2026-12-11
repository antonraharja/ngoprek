// Chapter 16 example: = where == was meant.
// This file compiles with a warning on purpose. Read the warning,
// run the program, then fix the condition so that it compares.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o assign exercises/16/03-assign-or-compare.c
// Run:     ./assign

#include <stdio.h>

int main(void) {
    int lives = 3;

    if (lives = 0) {
        puts("Game over.");
    } else {
        puts("Keep playing.");
    }
    printf("Lives left: %d\n", lives);
    return 0;
}
