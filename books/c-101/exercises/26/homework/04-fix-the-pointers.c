// Homework 26, problem 4: Fix the pointers.
//
// This file does not compile. Fix every error and warning GCC reports.
// Compile again after each fix: one more warning only shows up once the
// errors are gone. When it compiles with no warnings, it prints:
//   Health 100, gold 50
//   Health 70, gold 65
//   Potions: 2
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix-pointers exercises/26/homework/04-fix-the-pointers.c
// Run:     ./fix-pointers

#include <stdio.h>

void take_hit(int *health, int damage) {
    *health -= damage;
}

void add_gold(int *gold, int amount) {
    *gold += amount;
}

void add_potion(int *potions) {
    *potions++;
}

int main(void) {
    int health = 100;
    int gold = 50;
    int potions = 0;
    int *target;

    printf("Health %d, gold %d\n", health, gold);

    take_hit(health, 30);
    double *purse = &gold;
    add_gold(purse, 15);
    printf("Health %d, gold %d\n", health, gold);

    *target = 0;
    add_potion(&potions);
    add_potion(&potions);
    printf("Potions: %d\n", potions);
    return 0;
}
