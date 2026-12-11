// Homework 11, problem 1 -- solution.
//
// The variables are declared once, with a type. The second time only
// = is used, which replaces the old values.

#include <stdio.h>

int main(void) {
    int gold = 100;
    int level = 1;

    printf("Gold: %d, level: %d\n", gold, level);

    gold = 250;
    level = 2;
    printf("Gold: %d, level: %d\n", gold, level);
    return 0;
}
