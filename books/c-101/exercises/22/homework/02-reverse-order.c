// Homework 22, problem 2: Reverse order.
//
// Read five whole numbers, one per line, into an int array. Then print
// them on one line in the opposite order, separated by spaces. For
// 3, 8, 1, 9, 4 the last line is:
//   Reversed: 4 9 1 8 3
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o reverse-order exercises/22/homework/02-reverse-order.c
// Run:     ./reverse-order

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("Number 1: ");
    fgets(line, sizeof line, stdin);
    int first = atoi(line);

    // TODO: declare an array of five ints, read all five numbers into it
    // with a loop (replacing the read above), then print them backwards
    // in place of this placeholder line:
    printf("TODO: first number %d\n", first);
    return 0;
}
