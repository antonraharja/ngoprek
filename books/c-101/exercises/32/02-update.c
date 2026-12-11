// Chapter 32 example: functions that receive a pointer to a struct.
// player_heal and player_hit change the caller's player through
// struct player *; player_print only reads, so it takes
// const struct player *. No struct is copied in any of the calls.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o update exercises/32/02-update.c
// Run:     ./update

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int max_hp;
    int level;
};

void player_print(const struct player *p) {
    printf("%-8s HP %2d/%2d  level %d\n", p->name, p->hp, p->max_hp, p->level);
}

// Adds amount to the hit points, but not above max_hp.
void player_heal(struct player *p, int amount) {
    p->hp += amount;
    if (p->hp > p->max_hp) {
        p->hp = p->max_hp;
    }
}

// Takes damage away from the hit points, but not below 0.
void player_hit(struct player *p, int damage) {
    p->hp -= damage;
    if (p->hp < 0) {
        p->hp = 0;
    }
}

int main(void) {
    struct player hero = {.name = "Keiko", .hp = 30, .max_hp = 30, .level = 2};

    player_print(&hero);
    player_hit(&hero, 12);
    player_print(&hero);
    player_heal(&hero, 5);
    player_print(&hero);
    player_heal(&hero, 50);
    player_print(&hero);
    player_hit(&hero, 99);
    player_print(&hero);

    printf("sizeof(struct player): %zu, sizeof(struct player *): %zu\n",
           sizeof(struct player), sizeof(struct player *));
    return 0;
}
