// Chapter 33 example: enumerators with values of their own. An
// enumerator without "= value" is one more than the one before it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o explicit-values exercises/33/02-explicit-values.c
// Run:     ./explicit-values

#include <stdio.h>

enum coin { COIN_100 = 100, COIN_200 = 200, COIN_500 = 500, COIN_1000 = 1000 };

enum month { JANUARY = 1, FEBRUARY, MARCH, APRIL };

int main(void) {
    int total = 2 * COIN_500 + COIN_200 + 3 * COIN_100;
    printf("Total: Rp%d\n", total);
    printf("JANUARY=%d FEBRUARY=%d MARCH=%d APRIL=%d\n",
           JANUARY, FEBRUARY, MARCH, APRIL);
    return 0;
}
