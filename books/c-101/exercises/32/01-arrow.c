// Chapter 32 example: a pointer to a struct. (*p).hp reads a member
// through the pointer; p->hp is the short way to write the same thing.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o arrow exercises/32/01-arrow.c
// Run:     ./arrow

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player hero = {.name = "Keiko", .hp = 30, .level = 2};
    struct player *p = &hero;

    printf("address of hero: %p\n", (void *) &hero);
    printf("value of p:      %p\n", (void *) p);

    printf("(*p).hp = %d\n", (*p).hp);
    printf("p->hp   = %d\n", p->hp);

    p->hp -= 8;
    p->level++;
    printf("%s: %d HP, level %d\n", hero.name, hero.hp, hero.level);
    return 0;
}
