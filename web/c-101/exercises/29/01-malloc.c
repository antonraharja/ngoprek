// Chapter 29 example: an array whose size is known only when the
// program runs, taken from the heap with malloc and given back with free.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o malloc exercises/29/01-malloc.c
// Run:     ./malloc

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char line[50] = "";
    int count = 0;

    printf("How many readings? ");
    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\n");
        return 1;
    }
    if (sscanf(line, "%d", &count) != 1 || count < 1) {
        puts("Need a whole number of at least 1.");
        return 1;
    }

    int *readings = malloc(count * sizeof *readings);
    if (readings == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    int total = 0;
    for (int i = 0; i < count; i++) {
        printf("Reading %d: ", i + 1);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            free(readings);
            return 1;
        }
        readings[i] = atoi(line);
        total += readings[i];
    }

    double average = (double) total / count;
    printf("Average: %.1f\nAbove average:", average);
    for (int i = 0; i < count; i++) {
        if (readings[i] > average) {
            printf(" %d", readings[i]);
        }
    }
    printf("\n");

    free(readings);
    return 0;
}
