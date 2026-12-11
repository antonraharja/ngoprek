// Homework 29, problem 4 -- solution.
//
// 1. make_greeting checks malloc's result and passes NULL on.
// 2. Each greeting is freed after it is printed; before, every round of
//    the loop lost the block from the round before.
// 3. realloc's result goes into a temporary pointer. When it fails, the
//    old block is still in scores and is freed.
// 4. free comes after the last use of scores, not before it.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new greeting, or NULL. The caller must free it.
char *make_greeting(const char *name) {
    size_t size = strlen("Hello, !") + strlen(name) + 1;
    char *text = malloc(size);
    if (text == NULL) {
        return NULL;
    }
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
        free(greeting);
    }

    int *scores = malloc(2 * sizeof *scores);
    if (scores == NULL) {
        return 1;
    }
    scores[0] = 70;
    scores[1] = 85;

    int *bigger = realloc(scores, 4 * sizeof *scores);
    if (bigger == NULL) {
        free(scores);
        return 1;
    }
    scores = bigger;
    scores[2] = 90;
    scores[3] = 95;

    printf("Scores: %d %d %d %d\n", scores[0], scores[1], scores[2], scores[3]);
    free(scores);
    return 0;
}
