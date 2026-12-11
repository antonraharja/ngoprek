// Chapter 25 example: the dice program split into main.c, dice.c and dice.h.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o dice exercises/25/02-dice/main.c exercises/25/02-dice/dice.c
// Run:     ./dice

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "dice.h"

int main(void) {
    srand(time(NULL));

    printf("One six-sided die: %d\n", roll_die(6));
    printf("Two six-sided dice: %d\n", roll_dice(2, 6));
    printf("One twenty-sided die: %d\n", roll_die(20));
    printf("Dice rolled: %d\n", dice_rolls_made());
    return 0;
}
