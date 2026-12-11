// Homework 16, problem 3: Grade with switch.
//
// Prompt for a score from 0 to 100 and read it with fgets and atoi.
// If the score is below 0 or above 100, print:
//   Score must be from 0 to 100.
// Otherwise print the grade with the cutoffs of the chapter
// (90 A, 80 B, 70 C, 60 D, below that F), for example:
//   Grade: C
// Choose the grade with a switch on score / 10, not with an if chain.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o grade-switch exercises/16/homework/03-grade-switch.c
// Run:     ./grade-switch

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // TODO: read the score, check the range, then switch on score / 10,
    // in place of this placeholder line:
    puts("TODO: replace this line");
    return 0;
}
