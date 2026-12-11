// Homework 25, challenge -- solution: main.c holds only main.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o scores exercises/25/homework/solutions/05-split/main.c exercises/25/homework/solutions/05-split/stats.c
// Run:     ./scores

#include <stdio.h>

#include "stats.h"

int main(void) {
    const int SCORES[] = {72, 95, 64, 88, 81};
    size_t count = sizeof(SCORES) / sizeof(SCORES[0]);

    print_values("Scores", SCORES, count);
    printf("Lowest %d, highest %d\n", lowest(SCORES, count), highest(SCORES, count));
    printf("Average %.1f\n", average(SCORES, count));
    return 0;
}
