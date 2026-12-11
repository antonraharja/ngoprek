// Homework 12, problem 1 -- solution.
//
// Each compound assignment updates gold in place: gold += 40 is short
// for gold = gold + 40.

#include <stdio.h>

int main(void) {
    int gold = 100;

    printf("Start: %d\n", gold);

    gold += 40;
    printf("Found 40: %d\n", gold);

    gold -= 25;
    printf("Bought a sword: %d\n", gold);

    gold *= 2;
    printf("Doubled: %d\n", gold);
    return 0;
}
