// Chapter 29 example: read a line of any length. The buffer starts
// small and doubles with realloc whenever it is full.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o read-line exercises/29/07-read-line.c
// Run:     ./read-line
// End the input with Ctrl+D on a new line.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns the next line from stdin without its '\n', in a new block the
// caller must free. Returns NULL at the end of input (when no character
// was read) and when memory runs out.
char *read_line(void) {
    size_t capacity = 16;
    size_t length = 0;
    char *text = malloc(capacity);
    if (text == NULL) {
        return NULL;
    }

    int c = getchar();
    if (c == EOF) {
        free(text);
        return NULL;
    }
    while (c != '\n' && c != EOF) {
        if (length + 1 == capacity) {   // keep room for the '\0'
            char *bigger = realloc(text, capacity * 2);
            if (bigger == NULL) {
                free(text);
                return NULL;
            }
            text = bigger;
            capacity *= 2;
        }
        text[length] = (char) c;
        length++;
        c = getchar();
    }
    text[length] = '\0';
    return text;
}

int main(void) {
    int number = 0;

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        number++;
        printf("%d: %zu characters, starts \"%.10s\"\n", number, strlen(line), line);
        free(line);
    }
    printf("%d lines\n", number);
    return 0;
}
