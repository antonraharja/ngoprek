// Chapter 27 example: an array name used in an expression becomes a
// pointer to its first element.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o decay exercises/27/01-decay.c
// Run:     ./decay

#include <stdio.h>

int main(void) {
    int scores[5] = {90, 85, 72, 64, 99};
    int *p = scores;            // the same as p = &scores[0]

    printf("scores:     %p\n", (void *) scores);
    printf("&scores[0]: %p\n", (void *) &scores[0]);
    printf("p:          %p\n", (void *) p);

    printf("*p = %d, p[1] = %d, p[4] = %d\n", *p, p[1], p[4]);
    p[1] = 80;                  // changes scores[1]
    printf("scores[1] = %d\n", scores[1]);

    printf("sizeof(scores): %zu\n", sizeof(scores));
    printf("sizeof(p):      %zu\n", sizeof(p));
    return 0;
}
