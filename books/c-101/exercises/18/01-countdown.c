// Chapter 18 example: a while loop that counts down.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o countdown exercises/18/01-countdown.c
// Run:     ./countdown

#include <stdio.h>

int main(void) {
    int count = 5;

    while (count > 0) {
        printf("%d\n", count);
        count--;
    }

    printf("Lift off!\n");
    return 0;
}
