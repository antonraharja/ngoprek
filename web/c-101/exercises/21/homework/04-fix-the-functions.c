// Homework 21, problem 4: Fix the functions.
//
// This file does not compile. GCC reports errors for the two calls
// in main and also prints two warnings. Fix every message, without
// moving main, so that it compiles with no warnings and prints:
//   Damage 12 -> health 88
//   Damage 150 -> health 0
//   Alive: 0
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix-functions exercises/21/homework/04-fix-the-functions.c
// Run:     ./fix-functions

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int health = 100;

    health = take_damage(health, 12);
    printf("Damage 12 -> health %d\n", health);

    health = take_damage(health, 150);
    printf("Damage 150 -> health %d\n", health);

    printf("Alive: %d\n", is_alive(health));
    return 0;
}

int take_damage(int health, int damage) {
    if (damage >= health) {
        return 0;
    } else if (damage < health) {
        return health - damage;
    }
}

bool is_alive(int health, int max_health) {
    return health > 0;
}
