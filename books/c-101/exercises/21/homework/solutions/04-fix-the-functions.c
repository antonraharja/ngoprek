// Homework 21, problem 4 -- solution.
//
// 1. main calls take_damage and is_alive before their definitions, so
//    both get a prototype above main.
// 2. take_damage could reach its closing brace without a return. The
//    second test is the opposite of the first, so it becomes a plain
//    return after the if.
// 3. is_alive never used max_health, and main passes one argument, so
//    the parameter goes.

#include <stdbool.h>
#include <stdio.h>

int take_damage(int health, int damage);
bool is_alive(int health);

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
    }
    return health - damage;
}

bool is_alive(int health) {
    return health > 0;
}
