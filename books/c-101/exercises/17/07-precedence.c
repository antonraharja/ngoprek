// Chapter 17 example: ! before comparisons, && before ||.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o precedence exercises/17/07-precedence.c
// Run:     ./precedence

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    bool t = true;
    bool f = false;
    int lives = 0;
    int target = 5;

    printf("t || (f && f) = %d\n", t || (f && f));
    printf("(t || f) && f = %d\n", (t || f) && f);

    printf("(!lives) == target = %d\n", (!lives) == target);
    printf("!(lives == target) = %d\n", !(lives == target));
    return 0;
}
