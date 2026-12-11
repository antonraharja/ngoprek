// Homework 22, problem 1: Daily steps.
//
// The array below holds the steps walked on each day of one week.
// Print one line per day, numbered from 1, then the total and the
// average with one decimal:
//   Day 1: 4200
//   ...
//   Day 7: 7600
//   Total: 52600
//   Average: 7514.3
// Count the elements with sizeof; do not write 7 in the loop.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o steps exercises/22/homework/01-steps.c
// Run:     ./steps

#include <stdio.h>

int main(void) {
    int steps[7] = {4200, 8100, 6500, 10300, 3900, 12000, 7600};

    // TODO: one loop that prints each day and adds up the total, then
    // the total and the average, in place of this placeholder line:
    printf("TODO: first day %d\n", steps[0]);
    return 0;
}
