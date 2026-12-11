// Chapter 24 example: a global variable, which every function can read
// and change.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o global exercises/24/04-global.c
// Run:     ./global

#include <stdbool.h>
#include <stdio.h>

int gold = 0;

void earn(int amount) {
    gold += amount;
}

bool spend(int amount) {
    if (amount > gold) {
        return false;
    }
    gold -= amount;
    return true;
}

int main(void) {
    earn(30);
    if (spend(12)) {
        puts("Bought a potion.");
    }
    if (!spend(25)) {
        puts("Not enough gold for a sword.");
    }
    printf("Gold left: %d\n", gold);
    return 0;
}
