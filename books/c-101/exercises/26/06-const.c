// Chapter 26 example: const with pointers. A pointer to const int can
// read but not change the variable; a const pointer cannot be moved.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o const exercises/26/06-const.c
// Run:     ./const

#include <stdio.h>

void show(const int *value) {
    printf("Value: %d\n", *value);
}

int main(void) {
    int health = 100;
    int mana = 40;

    const int *reader = &health;    // may not change health through reader
    printf("reader sees %d\n", *reader);
    reader = &mana;                 // may point somewhere else
    printf("reader sees %d\n", *reader);

    int *const fixed = &health;     // always points to health
    *fixed = 80;                    // may change health
    printf("health is %d\n", health);

    show(&health);
    show(&mana);
    return 0;
}
