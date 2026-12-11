// Chapter 22 example: declare an int array, read and change elements, loop over it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o first-array exercises/22/01-first-array.c
// Run:     ./first-array

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};

    printf("First score: %d\n", scores[0]);
    printf("Last score:  %d\n", scores[4]);

    scores[2] = 75;             // replace the third score
    scores[3] += 10;            // add 10 to the fourth score

    for (size_t i = 0; i < 5; i++) {
        printf("scores[%zu] = %d\n", i, scores[i]);
    }
    return 0;
}
