// Chapter 31 example: = copies a whole struct, every member, including
// the char array inside it. The copy and the original are separate
// values afterwards.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/31/02-copy.c
// Run:     ./copy

#include <stdio.h>

struct player {
    char name[20];
    int hp;
    int level;
};

int main(void) {
    struct player original = {.name = "Keiko", .hp = 30, .level = 2};
    struct player saved = original;             // copies all 28 bytes

    original.hp = 5;
    original.name[0] = 'M';

    printf("original: %s, %d HP\n", original.name, original.hp);
    printf("saved:    %s, %d HP\n", saved.name, saved.hp);

    original = saved;                           // restore everything
    printf("restored: %s, %d HP\n", original.name, original.hp);
    return 0;
}
