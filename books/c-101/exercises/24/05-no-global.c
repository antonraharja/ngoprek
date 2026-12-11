// Chapter 24 example: the same shop without a global variable. gold
// belongs to main; the functions get it as a parameter and return
// what changes.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o no-global exercises/24/05-no-global.c
// Run:     ./no-global

#include <stdbool.h>
#include <stdio.h>

int earn(int gold, int amount) {
    return gold + amount;
}

bool can_afford(int gold, int price) {
    return price <= gold;
}

int main(void) {
    int gold = 0;

    gold = earn(gold, 30);
    if (can_afford(gold, 12)) {
        gold -= 12;
        puts("Bought a potion.");
    }
    if (!can_afford(gold, 25)) {
        puts("Not enough gold for a sword.");
    }
    printf("Gold left: %d\n", gold);
    return 0;
}
