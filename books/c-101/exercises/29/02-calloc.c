// Chapter 29 example: calloc gives memory that is already set to zero,
// here one counter per letter of the alphabet.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o calloc exercises/29/02-calloc.c
// Run:     ./calloc

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    const char *text = "She sells sea shells by the sea shore";
    size_t *counts = calloc(26, sizeof *counts);
    if (counts == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    for (const char *p = text; *p != '\0'; p++) {
        bool is_letter = isalpha(*p);
        if (is_letter) {
            counts[tolower(*p) - 'a']++;
        }
    }

    for (size_t i = 0; i < 26; i++) {
        if (counts[i] > 0) {
            printf("%c: %zu\n", (char) ('a' + i), counts[i]);
        }
    }

    free(counts);
    return 0;
}
