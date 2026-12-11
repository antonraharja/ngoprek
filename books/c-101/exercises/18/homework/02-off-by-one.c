// Homework 18, problem 2: Off by one.
//
// This program should print the table of 7 from 7 x 1 to 7 x 10:
//   7 x 1 = 7
//   7 x 2 = 14
//   ...
//   7 x 10 = 70
// It compiles without a warning, but the output is wrong. Run it,
// compare the first and the last line with the ones above, and fix
// the for line. Change nothing else.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o offbyone exercises/18/homework/02-off-by-one.c
// Run:     ./offbyone

#include <stdio.h>

int main(void) {
    for (int i = 0; i < 10; i++) {
        printf("7 x %d = %d\n", i, 7 * i);
    }
    return 0;
}
