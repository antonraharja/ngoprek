// Chapter 25 example: #define constants next to a const variable.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o define exercises/25/04-define.c
// Run:     ./define

#include <stdio.h>

#define PLAYERS 3
#define SIDES 6

int main(void) {
    const int ROUNDS = 5;
    int totals[PLAYERS] = {0};

    printf("%d players, %d rounds, %d-sided die\n", PLAYERS, ROUNDS, SIDES);
    printf("totals has %zu elements\n", sizeof(totals) / sizeof(totals[0]));
    return 0;
}
