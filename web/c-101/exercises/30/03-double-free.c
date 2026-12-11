// Chapter 30 example: this program has a bug on purpose. winner is a
// second pointer to one of the names, and the program frees through
// both: the list frees every name, then winner frees one of them again.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o double-free exercises/30/03-double-free.c
// Run:     ./double-free

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

void free_names(char *names[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        free(names[i]);
    }
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    int scores[3] = {82, 91, 67};
    char *names[3] = {NULL};

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            free_names(names, i);
            return 1;
        }
    }

    size_t best = 0;
    for (size_t i = 1; i < 3; i++) {
        if (scores[i] > scores[best]) {
            best = i;
        }
    }
    char *winner = names[best];
    printf("Winner: %s\n", winner);

    free_names(names, 3);
    free(winner);                       // BUG: names[best] is already freed
    return 0;
}
