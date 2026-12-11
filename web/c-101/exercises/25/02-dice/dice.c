// Chapter 25 example: the dice module. The definitions of the functions
// declared in dice.h, plus a counter and a helper that are private to
// this file.

#include <stdlib.h>

#include "dice.h"

static int rolls_made = 0;

static int at_least_two(int sides) {
    if (sides < 2) {
        return 2;
    }
    return sides;
}

int roll_die(int sides) {
    rolls_made++;
    return rand() % at_least_two(sides) + 1;
}

int roll_dice(int count, int sides) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += roll_die(sides);
    }
    return total;
}

int dice_rolls_made(void) {
    return rolls_made;
}
