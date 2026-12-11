// Chapter 29 example: copy_string, a heap copy of a string. Each name
// read into the one line buffer is copied, so the list keeps its own
// text when the buffer is reused.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o copy-string exercises/29/06-copy-string.c
// Run:     ./copy-string

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;     // the characters and the '\0'
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

int main(void) {
    char line[50] = "";
    char *names[3] = {NULL};
    size_t count = 0;

    while (count < 3) {
        printf("Name %zu: ", count + 1);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\n");
            break;
        }
        line[strcspn(line, "\n")] = '\0';

        names[count] = copy_string(line);
        if (names[count] == NULL) {
            puts("Not enough memory.");
            break;
        }
        count++;
    }

    for (size_t i = 0; i < count; i++) {
        printf("%zu. %s\n", i + 1, names[i]);
    }

    for (size_t i = 0; i < count; i++) {
        free(names[i]);                 // main owns every copy
    }
    return 0;
}
