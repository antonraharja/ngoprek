// Chapter 17 example: any value that is not zero counts as true.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o nonzero exercises/17/02-nonzero.c
// Run:     ./nonzero

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int lives = 3;
    int gold = 0;
    int debt = -20;

    if (lives) {
        puts("lives is not zero: true");
    }
    if (gold) {
        puts("gold is not zero: true");
    } else {
        puts("gold is zero: false");
    }
    if (debt) {
        puts("debt is not zero: true");
    }

    printf("!lives = %d\n", !lives);
    printf("!gold  = %d\n", !gold);

    bool has_gold = gold;
    bool in_debt = debt;
    printf("has_gold = %d, in_debt = %d\n", has_gold, in_debt);
    return 0;
}
