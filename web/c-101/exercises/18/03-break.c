// Chapter 18 example: leave a loop early with break.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o break exercises/18/03-break.c
// Run:     ./break

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int n = 1;

    while (true) {
        if (n * n > 200) {
            break;
        }
        n++;
    }

    printf("The first number whose square is over 200 is %d.\n", n);
    return 0;
}
