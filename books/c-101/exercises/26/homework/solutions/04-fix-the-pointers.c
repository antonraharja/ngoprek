// Homework 26, problem 4 -- solution.
//
// take_hit needs the address of health: &health. purse must have the
// type of what it points to: int *. *potions++ moved the pointer
// instead of adding to the int; (*potions)++ adds to the int. target
// pointed nowhere and was not needed, so it is gone.

#include <stdio.h>

void take_hit(int *health, int damage) {
    *health -= damage;
}

void add_gold(int *gold, int amount) {
    *gold += amount;
}

void add_potion(int *potions) {
    (*potions)++;
}

int main(void) {
    int health = 100;
    int gold = 50;
    int potions = 0;

    printf("Health %d, gold %d\n", health, gold);

    take_hit(&health, 30);
    int *purse = &gold;
    add_gold(purse, 15);
    printf("Health %d, gold %d\n", health, gold);

    add_potion(&potions);
    add_potion(&potions);
    printf("Potions: %d\n", potions);
    return 0;
}
