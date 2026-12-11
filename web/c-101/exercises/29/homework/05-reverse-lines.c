// Homework 29, challenge: Lines in reverse.
//
// Read every line of the input, of any length, with read_line from
// exercises/29/07-read-line.c (copied below). Keep the lines in a
// growable array of char * (a char ** with a count and a capacity).
// At the end of input, print the lines in reverse order, numbered by
// their original position, then free every line and the array.
// For the input one, two, three:
//   3: three
//   2: two
//   1: one
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o reverse-lines exercises/29/homework/05-reverse-lines.c
// Run:     ./reverse-lines
// End the input with Ctrl+D on a new line.

#include <stdio.h>
#include <stdlib.h>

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
    // TODO: char **lines = NULL; with a count and a capacity.
    // TODO: read lines until read_line returns NULL, growing lines.
    // TODO: print in reverse, then free each line and lines itself.
    puts("TODO: replace this line");
    return 0;
}
