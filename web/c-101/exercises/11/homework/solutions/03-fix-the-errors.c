// Homework 11, problem 3 -- solution.
//
// Fixes: added #include <stdbool.h> for bool, removed the assignment
// to the constant MAX_HP, and corrected HP to hp (names are case
// sensitive).

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    const int MAX_HP = 100;
    int hp = 80;
    bool alive = true;

    printf("HP: %d of %d\n", hp, MAX_HP);
    printf("Alive: %d\n", alive);
    return 0;
}
