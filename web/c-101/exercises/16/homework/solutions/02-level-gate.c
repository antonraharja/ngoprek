// Homework 16, problem 2 -- solution.
//
// The outer if splits on the level, the inner ifs split on the key.
// Each of the four combinations ends in exactly one puts.

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    int level = 12;
    bool has_key = false;

    if (level >= 10) {
        if (has_key) {
            puts("You can enter the dungeon.");
        } else {
            puts("Missing the key.");
        }
    } else {
        if (has_key) {
            puts("Level too low.");
        } else {
            puts("Level too low and missing the key.");
        }
    }
    return 0;
}
