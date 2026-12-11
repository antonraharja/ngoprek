// Chapter 30 example: this program has two leaks on purpose. Each
// shouted copy is printed and never freed, and at the end neither the
// names nor the array that holds them are freed. The output is right;
// LeakSanitizer reports the leaks when the program ends.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o leak exercises/30/04-leak.c
// Run:     ./leak

#include <ctype.h>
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

// Returns a new upper-case copy of text, or NULL. The caller must free it.
char *shout(const char *text) {
    char *loud = copy_string(text);
    if (loud == NULL) {
        return NULL;
    }
    for (char *p = loud; *p != '\0'; p++) {
        *p = (char) toupper(*p);
    }
    return loud;
}

int main(void) {
    const char *originals[3] = {"Ana", "Keiko", "Budi"};
    char **names = malloc(3 * sizeof *names);
    if (names == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    for (size_t i = 0; i < 3; i++) {
        names[i] = copy_string(originals[i]);
        if (names[i] == NULL) {
            puts("Not enough memory.");
            return 1;
        }
    }

    for (size_t i = 0; i < 3; i++) {
        char *loud = shout(names[i]);
        if (loud == NULL) {
            puts("Not enough memory.");
            return 1;
        }
        printf("%s! ", loud);           // BUG: loud is never freed
    }
    printf("\n");

    return 0;                           // BUG: names and the array leak
}
