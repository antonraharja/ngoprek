// Chapter 31 example: a struct type, struct player, that keeps a name,
// hit points and a level together. Three ways to give a struct its
// first values, and the . operator to read and change one member.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o player exercises/31/01-player.c
// Run:     ./player

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player hero = {"Keiko", 30, 2};      // in member order
    struct player rival = {.level = 3, .name = "Budi", .hp = 25};
    struct player empty = {0};                  // every member 0

    printf("%s: %d HP, level %d\n", hero.name, hero.hp, hero.level);
    printf("%s: %d HP, level %d\n", rival.name, rival.hp, rival.level);
    printf("\"%s\": %d HP, level %d\n", empty.name, empty.hp, empty.level);

    hero.hp -= 12;
    rival.level++;
    printf("%s now has %d HP; %s is level %d\n", hero.name, hero.hp, rival.name, rival.level);
    return 0;
}
