// Chapter 32 example: a struct on the heap. player_new takes the
// memory with malloc(sizeof *p), fills every member and returns the
// pointer; the caller owns the struct and frees it with one free.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o heap-struct exercises/32/03-heap-struct.c
// Run:     ./heap-struct

#include <stdio.h>
#include <stdlib.h>

struct player {
    char name[20];
    int hp;
    int level;
};

// Returns a new player, or NULL. The caller must free it.
struct player *player_new(const char *name, int hp) {
    struct player *p = malloc(sizeof *p);
    if (p == NULL) {
        return NULL;
    }
    snprintf(p->name, sizeof(p->name), "%s", name);
    p->hp = hp;
    p->level = 1;
    return p;
}

void player_print(const struct player *p) {
    printf("%s: %d HP, level %d\n", p->name, p->hp, p->level);
}

int main(void) {
    struct player *team[3] = {NULL};
    const char *names[3] = {"Ana", "Budi", "Keiko"};

    for (size_t i = 0; i < 3; i++) {
        team[i] = player_new(names[i], 20 + 5 * (int) i);
        if (team[i] == NULL) {
            puts("Not enough memory.");
            for (size_t j = 0; j < i; j++) {
                free(team[j]);
            }
            return 1;
        }
    }

    team[1]->level = 4;
    for (size_t i = 0; i < 3; i++) {
        player_print(team[i]);
    }

    for (size_t i = 0; i < 3; i++) {
        free(team[i]);
    }
    return 0;
}
