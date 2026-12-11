// Homework 16, problem 2: Level gate.
//
// Print "You can enter the dungeon." only when level is at least 10
// and has_key is true. Otherwise print exactly one of:
//   Level too low.
//   Missing the key.
//   Level too low and missing the key.
// Use if and else only (one if inside another is allowed). Change the
// two values at the top and run it again to try all four cases.
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o gate exercises/16/homework/02-level-gate.c
// Run:     ./gate

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 12;
    bool has_key = false;

    // TODO: decide which message to print, in place of these lines:
    printf("Level %d, key %d\n", level, has_key);
    puts("TODO: replace this line");
    return 0;
}
