// Homework 19, challenge: Hollow box.
//
// Ask for a size, then print a square of that size where only the
// border is # and the inside is spaces. For size 5:
//   #####
//   #   #
//   #   #
//   #   #
//   #####
// A size of 1 prints a single #. A size of 0 or less prints nothing.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o box exercises/19/homework/05-hollow-box.c
// Run:     ./box

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Size: ");
    fgets(line, sizeof line, stdin);
    int size = atoi(line);

    // TODO: write the nested loops here, in place of this placeholder line:
    printf("TODO: size %d\n", size);
    return 0;
}
