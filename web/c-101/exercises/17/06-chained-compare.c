// Chapter 17 example: 1 <= x <= 10 does not mean what it says.
// This file compiles with warnings on purpose. Read the warnings, run
// the program with 50, then fix the condition with &&.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o chained exercises/17/06-chained-compare.c
// Run:     ./chained

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";

    printf("A number from 1 to 10: ");
    fgets(line, sizeof line, stdin);
    int x = atoi(line);

    if (1 <= x <= 10) {
        printf("%d is in range.\n", x);
    } else {
        printf("%d is out of range.\n", x);
    }
    return 0;
}
