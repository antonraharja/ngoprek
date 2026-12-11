// Chapter 26 example: every variable has an address. & gives it, and
// printf prints it with %p.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o addresses exercises/26/01-addresses.c
// Run:     ./addresses

#include <stdio.h>

int main(void) {
    int score = 90;
    int lives = 3;
    double price = 2.50;

    printf("score = %d, stored at %p\n", score, (void *) &score);
    printf("lives = %d, stored at %p\n", lives, (void *) &lives);
    printf("price = %.2f, stored at %p\n", price, (void *) &price);

    printf("sizeof(score):  %zu\n", sizeof(score));
    printf("sizeof(&score): %zu\n", sizeof(&score));
    printf("sizeof(&price): %zu\n", sizeof(&price));
    return 0;
}
