// Chapter 33 example: an enum gives names to a small set of values.
// The names stand for whole numbers: NORTH is 0, EAST 1, and so on.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o enum exercises/33/01-enum.c
// Run:     ./enum

#include <stdio.h>

enum direction { NORTH, EAST, SOUTH, WEST };

// Returns the direction after a quarter turn to the right.
enum direction turn_right(enum direction facing) {
    return (facing + 1) % 4;
}

int main(void) {
    enum direction facing = NORTH;
    printf("NORTH=%d EAST=%d SOUTH=%d WEST=%d\n", NORTH, EAST, SOUTH, WEST);
    printf("sizeof(facing) = %zu\n", sizeof(facing));

    for (int i = 0; i < 5; i++) {
        printf("Facing %d\n", facing);
        facing = turn_right(facing);
    }
    return 0;
}
