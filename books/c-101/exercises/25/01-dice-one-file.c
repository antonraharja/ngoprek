// Chapter 25 example: a small dice program in one file, before the split.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o dice-one exercises/25/01-dice-one-file.c
// Run:     ./dice-one

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int roll_die(int sides);
int roll_dice(int count, int sides);

int main(void) {
    srand(time(NULL));

    printf("One six-sided die: %d\n", roll_die(6));
    printf("Two six-sided dice: %d\n", roll_dice(2, 6));
    printf("One twenty-sided die: %d\n", roll_die(20));
    return 0;
}

int roll_die(int sides) {
    return rand() % sides + 1;
}

int roll_dice(int count, int sides) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += roll_die(sides);
    }
    return total;
}
