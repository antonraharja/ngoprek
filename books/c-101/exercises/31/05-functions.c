// Chapter 31 example: structs as parameters and return values. Both
// are copies: a function that changes its parameter changes its own
// copy, and a function that builds a struct returns all of it.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o functions exercises/31/05-functions.c
// Run:     ./functions

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

// Returns a new player at level 1 with full hit points.
struct player make_player(const char *name) {
    struct player p = {.hp = 20, .level = 1};
    snprintf(p.name, sizeof(p.name), "%s", name);
    return p;
}

void print_player(struct player p) {
    printf("%-8s HP %3d  level %d\n", p.name, p.hp, p.level);
}

// Does not work: p is a copy, and the copy ends when the function returns.
void heal_copy(struct player p, int amount) {
    p.hp += amount;
}

// Returns the player one level higher, with 5 more hit points.
struct player level_up(struct player p) {
    p.level++;
    p.hp += 5;
    return p;
}

int main(void) {
    struct player hero = make_player("Keiko");
    print_player(hero);

    heal_copy(hero, 10);
    print_player(hero);

    hero = level_up(hero);
    print_player(hero);
    return 0;
}
