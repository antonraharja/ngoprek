// Chapter 33 example: a switch over an enum, with no default. If a case
// is missing, -Wall makes GCC name the enumerator it does not handle.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o switch exercises/33/03-switch.c
// Run:     ./switch

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST };

// Returns the name of a direction.
const char *direction_name(enum direction d) {
    switch (d) {
    case NORTH:
        return "north";
    case EAST:
        return "east";
    case SOUTH:
        return "south";
    case WEST:
        return "west";
    }
    return "unknown";
}

// Returns the direction that points the other way.
enum direction opposite(enum direction d) {
    switch (d) {
    case NORTH:
        return SOUTH;
    case EAST:
        return WEST;
    case SOUTH:
        return NORTH;
    case WEST:
        return EAST;
    }
    return d;
}

int main(void) {
    enum direction d = EAST;
    printf("%s is the opposite of %s\n",
           direction_name(opposite(d)), direction_name(d));
    printf("A bad value: %s\n", direction_name(7));
    return 0;
}
