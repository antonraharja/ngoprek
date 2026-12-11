// Chapter 22 example: copy an array one element at a time.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy exercises/22/05-copy.c
// Run:     ./copy

#include <stdio.h>

int main(void) {
    int original[4] = {10, 20, 30, 40};
    int copy[4] = {0};
    size_t count = sizeof(original) / sizeof(original[0]);

    for (size_t i = 0; i < count; i++) {
        copy[i] = original[i];
    }

    copy[0] = 99;               // changes only the copy

    for (size_t i = 0; i < count; i++) {
        printf("original[%zu] = %d, copy[%zu] = %d\n", i, original[i], i, copy[i]);
    }
    return 0;
}
