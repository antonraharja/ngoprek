// Chapter 36 example: read a whole file into one string on the heap.
// read_file grows its block with realloc, the way read_line of
// Chapter 29 does, but reads with fgetc from the file until EOF, so
// the string keeps every '\n'.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-file exercises/36/07-read-file.c
// Run:     ./read-file

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the whole content of path as a string, or NULL when the file
// cannot be opened or memory runs out. The caller must free it.
char *read_file(const char *path) {
    FILE *in = fopen(path, "r");
    if (in == NULL) {
        return NULL;
    }

    size_t capacity = 64;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        fclose(in);
        return NULL;
    }

    int c = fgetc(in);
    while (c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                fclose(in);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = fgetc(in);
    }
    text[length] = '\0';
    fclose(in);
    return text;
}

int main(void) {
    const char *path = "exercises/36/poem.txt";
    char *text = read_file(path);
    if (text == NULL) {
        perror(path);
        return 1;
    }

    size_t bytes = strlen(text);
    int lines = 0;
    for (size_t i = 0; i < bytes; i++) {
        if (text[i] == '\n') {
            lines++;
        }
    }
    printf("%s: %zu bytes, %d lines\n", path, bytes, lines);
    printf("First line: %.*s\n", (int) strcspn(text, "\n"), text);

    const char *found = strstr(text, "sky");
    if (found != NULL) {
        printf("\"sky\" starts at byte %td\n", found - text);
    }

    free(text);
    return 0;
}
