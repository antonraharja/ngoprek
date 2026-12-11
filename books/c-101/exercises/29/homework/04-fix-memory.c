// Homework 29, problem 4: Fix the memory mistakes.
//
// This program has four mistakes with heap memory. GCC warns about one
// of them; the other three compile without a word. Find and fix each:
//   - a malloc result that is used without a NULL check,
//   - a block that is never freed (a leak),
//   - a block that is used after it was freed,
//   - a realloc that loses the old block when it fails.
// The fixed program prints:
//   Hello, Keiko!
//   Hello, Budi!
//   Scores: 70 85 90 95
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o fix-memory exercises/29/homework/04-fix-memory.c
// Run:     ./fix-memory

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new greeting. The caller must free it.
char *make_greeting(const char *name) {
    size_t size = strlen("Hello, !") + strlen(name) + 1;
    char *text = malloc(size);
    snprintf(text, size, "Hello, %s!", name);
    return text;
}

int main(void) {
    const char *names[2] = {"Keiko", "Budi"};

    for (size_t i = 0; i < 2; i++) {
        char *greeting = make_greeting(names[i]);
        if (greeting == NULL) {
            return 1;
        }
        puts(greeting);
    }

    int *scores = malloc(2 * sizeof *scores);
    if (scores == NULL) {
        return 1;
    }
    scores[0] = 70;
    scores[1] = 85;

    scores = realloc(scores, 4 * sizeof *scores);
    if (scores == NULL) {
        return 1;
    }
    scores[2] = 90;
    scores[3] = 95;

    free(scores);
    printf("Scores: %d %d %d %d\n", scores[0], scores[1], scores[2], scores[3]);
    return 0;
}
