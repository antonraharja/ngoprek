// Homework 29, problem 3: Numbers above the average.
//
// Read whole numbers, one per line, until the end of input. Keep them
// in a list that starts with capacity 2 and doubles with realloc (use a
// temporary pointer). Skip a line that is not a number with "Skipped.".
// Then print how many were read, the capacity, the average, and the
// numbers above the average. With no numbers, print "No numbers.".
// For the input 12, 7, x, 30, 18, 3:
//   Skipped.
//   5 numbers, capacity 8
//   Average: 14.0
//   Above average: 30 18
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o number-list exercises/29/homework/03-number-list.c
// Run:     ./number-list
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    // TODO: the list: a pointer, a count and a capacity.
    while (fgets(line, sizeof line, stdin) != NULL) {
        // TODO: read the number, grow the list when it is full, store it.
    }
    // TODO: print the results, then free the list.
    puts("TODO: replace this line");
    return 0;
}
