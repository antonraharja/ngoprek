// Chapter 30 example: this program has a bug on purpose. main frees the
// names, then prints the longest one, which was one of the freed blocks.
// GCC does not warn, because the free happens inside another function.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o use-after-free exercises/30/02-use-after-free.c
// Run:     ./use-after-free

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

// Returns the longest name. It points into the list; it is not a copy.
const char *longest_name(char *names[], size_t count) {
    const char *longest = names[0];
    for (size_t i = 1; i < count; i++) {
        if (strlen(names[i]) > strlen(longest)) {
            longest = names[i];
        }
    }
    return longest;
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    char *names[3] = {NULL};

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            free_names(names, i);
            return 1;
        }
    }

    const char *longest = longest_name(names, 3);
    free_names(names, 3);
    printf("Longest: %s\n", longest);    // BUG: longest was freed above
    return 0;
}
