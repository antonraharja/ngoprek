// Homework 30, challenge -- solution.
//
// Four fixes, in the order AddressSanitizer reports the bugs with the
// test input:
// 1. heap-buffer-overflow, WRITE of size 8 at lines[count] = line: the
//    array was sized with sizeof **lines (1 byte, a char) instead of
//    sizeof *lines (8 bytes, a char *).
// 2. heap-buffer-overflow, WRITE of size 1 in read_line, for the line
//    of 16 characters: the check length == capacity left no room for
//    the '\0'. It must be length + 1 == capacity.
// 3. heap-use-after-free in strcmp, called from qsort: the empty line
//    was freed and then stored anyway, because continue was missing.
// 4. LeakSanitizer: free(lines) freed only the array; every line leaked.
//    Each line is freed first, then the array.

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
            continue;
        }
        if (count == capacity) {
            size_t new_capacity = 4;
            if (capacity > 0) {
                new_capacity = capacity * 2;
            }
            char **bigger = realloc(lines, new_capacity * sizeof *lines);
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

    for (size_t i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
    return 0;
}
