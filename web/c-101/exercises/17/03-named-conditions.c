// Chapter 17 example: store a condition in a bool with a good name.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o named exercises/17/03-named-conditions.c
// Run:     ./named

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 12;
    bool has_key = true;
    bool is_night = false;

    bool can_enter = level >= 10 && has_key;
    bool needs_torch = is_night || level < 5;

    if (can_enter) {
        puts("You can enter the dungeon.");
    }
    if (!needs_torch) {
        puts("No torch needed.");
    }
    printf("can_enter = %d, needs_torch = %d\n", can_enter, needs_torch);
    return 0;
}
