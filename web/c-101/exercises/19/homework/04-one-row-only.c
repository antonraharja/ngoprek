// Homework 19, problem 4: One row only.
//
// This program should print a block of dots 4 wide and 3 tall:
//   ....
//   ....
//   ....
// It compiles without a warning, but prints only one row. Trace the
// value of i by hand to find out why, then fix it so that it prints
// all three rows. Use the names row and col for the two counters.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o onerow exercises/19/homework/04-one-row-only.c
// Run:     ./onerow

#include <stdio.h>

int main(void) {
    int i = 0;

    for (i = 1; i <= 3; i++) {
        for (i = 1; i <= 4; i++) {
            printf(".");
        }
        printf("\n");
    }
    return 0;
}
