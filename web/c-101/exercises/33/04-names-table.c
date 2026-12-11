// Chapter 33 example: a COUNT enumerator at the end gives the number of
// values. It sizes a table of names indexed by the enum, and a loop can
// go over every value.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o names-table exercises/33/04-names-table.c
// Run:     ./names-table

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST, DIRECTION_COUNT };

static const char *const DIRECTION_NAMES[DIRECTION_COUNT] = {
    [NORTH] = "north",
    [EAST] = "east",
    [SOUTH] = "south",
    [WEST] = "west",
};

// How far one step in each direction moves on a map.
static const int STEP_X[DIRECTION_COUNT] = {[EAST] = 1, [WEST] = -1};
static const int STEP_Y[DIRECTION_COUNT] = {[NORTH] = -1, [SOUTH] = 1};

int main(void) {
    for (enum direction d = NORTH; d < DIRECTION_COUNT; d++) {
        printf("%-5s x %2d, y %2d\n", DIRECTION_NAMES[d], STEP_X[d], STEP_Y[d]);
    }

    int x = 0;
    int y = 0;
    enum direction path[5] = {NORTH, NORTH, EAST, SOUTH, EAST};
    for (size_t i = 0; i < 5; i++) {
        x += STEP_X[path[i]];
        y += STEP_Y[path[i]];
    }
    printf("After the path: x %d, y %d\n", x, y);
    return 0;
}
