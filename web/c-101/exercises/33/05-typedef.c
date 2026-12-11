// Chapter 33 example: typedef gives a type a second name. Here it names
// the type of a qsort compare function, so a table of compare functions
// and a parameter that takes one are easy to read.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o typedef exercises/33/05-typedef.c
// Run:     ./typedef

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*compare_fn)(const void *a, const void *b);

struct player {
    char name[20];
    int score;
};

enum sort_order { BY_NAME, BY_SCORE, SORT_ORDER_COUNT };

int compare_by_name(const void *a, const void *b) {
    const struct player *left = a;
    const struct player *right = b;
    return strcmp(left->name, right->name);
}

// Highest score first.
int compare_by_score(const void *a, const void *b) {
    const struct player *left = a;
    const struct player *right = b;
    if (left->score > right->score) {
        return -1;
    }
    if (left->score < right->score) {
        return 1;
    }
    return 0;
}

static const compare_fn COMPARERS[SORT_ORDER_COUNT] = {
    [BY_NAME] = compare_by_name,
    [BY_SCORE] = compare_by_score,
};

static const char *const ORDER_NAMES[SORT_ORDER_COUNT] = {
    [BY_NAME] = "By name",
    [BY_SCORE] = "By score",
};

void print_players(const struct player *players, size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("  %-6s %3d\n", players[i].name, players[i].score);
    }
}

void sort_players(struct player *players, size_t count, compare_fn compare) {
    qsort(players, count, sizeof *players, compare);
}

int main(void) {
    struct player players[4] = {
        {.name = "Keiko", .score = 82},
        {.name = "Budi", .score = 95},
        {.name = "Ana", .score = 77},
        {.name = "Mei", .score = 88},
    };

    for (enum sort_order order = BY_NAME; order < SORT_ORDER_COUNT; order++) {
        sort_players(players, 4, COMPARERS[order]);
        printf("%s:\n", ORDER_NAMES[order]);
        print_players(players, 4);
    }
    return 0;
}
