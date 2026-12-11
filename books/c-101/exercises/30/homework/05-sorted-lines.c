// Homework 30, challenge: Make it run clean.
//
// The program reads lines until the end of input, skips empty lines,
// sorts the rest and prints each different line once. It has four
// memory bugs. AddressSanitizer stops at the first error it finds, so
// fix them one at a time: run, read the report, fix, run again, until
// the run ends with no report. Some bugs only show with certain input,
// so test with this input, which has an empty line and a line of
// exactly 16 characters:
//   printf 'pear\napple\n\nwatermelon juice\npear\nfig\n' | ./sorted-lines
// The fixed program prints:
//   apple
//   fig
//   pear
//   watermelon juice
//   4 different lines
//
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o sorted-lines exercises/30/homework/05-sorted-lines.c
// Run:     ./sorted-lines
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
        if (length == capacity) {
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

int compare_pointers(const void *a, const void *b) {
    const char *const *left = a;
    const char *const *right = b;
    return strcmp(*left, *right);
}

int main(void) {
    char **lines = NULL;
    size_t count = 0;
    size_t capacity = 0;

    while (true) {
        char *line = read_line();
        if (line == NULL) {
            break;
        }
        if (line[0] == '\0') {
            free(line);                 // skip empty lines
        }
        if (count == capacity) {
            size_t new_capacity = 4;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            char **bigger = realloc(lines, new_capacity * sizeof **lines);
            if (bigger == NULL) {
                puts("Not enough memory.");
                free(line);
                break;
            }
            lines = bigger;
            capacity = new_capacity;
        }
        lines[count] = line;
        count++;
    }

    qsort(lines, count, sizeof *lines, compare_pointers);

    size_t different = 0;
    for (size_t i = 0; i < count; i++) {
        if (i == 0 || strcmp(lines[i], lines[i - 1]) != 0) {
            puts(lines[i]);
            different++;
        }
    }
    printf("%zu different lines\n", different);

    free(lines);
    return 0;
}
