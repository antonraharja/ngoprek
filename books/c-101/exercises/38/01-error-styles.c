// Chapter 38 example: four ways a C function reports that it failed.
//   1. It returns bool, and hands the result back through a pointer.
//   2. It returns a pointer, and NULL means failure.
//   3. It returns a number, and -1 means failure.
//   4. A library function sets errno, and strerror turns it into text.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o error-styles exercises/38/01-error-styles.c
// Run:     ./error-styles

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Style 1. Stores a / b in *result. Returns false, and leaves *result
// unchanged, when b is 0.
bool divide(int a, int b, int *result) {
    if (b == 0) {
        return false;
    }
    *result = a / b;
    return true;
}

// Style 2. Returns a new copy of text, or NULL when there is not enough
// memory. The caller must free it.
char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = malloc(size);
    if (copy != NULL) {
        memcpy(copy, text, size);
    }
    return copy;
}

// Style 3. Returns the index of the first wanted in text, or -1 if there
// is none. A real index is never negative.
int find_char(const char *text, char wanted) {
    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == wanted) {
            return (int) i;
        }
    }
    return -1;
}

int main(void) {
    int quotient = 0;
    if (divide(7, 0, &quotient)) {
        printf("1. 7 / 0 is %d\n", quotient);
    } else {
        printf("1. divide failed: cannot divide by zero\n");
    }

    char *copy = copy_string("hello");
    if (copy == NULL) {
        printf("2. copy_string failed: not enough memory\n");
    } else {
        printf("2. copy_string made \"%s\"\n", copy);
        free(copy);
    }

    int at = find_char("hello", 'z');
    if (at == -1) {
        printf("3. find_char failed: no 'z' in \"hello\"\n");
    } else {
        printf("3. find_char found 'z' at %d\n", at);
    }

    // Style 4. fopen returns NULL, and errno says why.
    FILE *file = fopen("no-such-file.txt", "r");
    if (file == NULL) {
        int saved = errno;              // the next library call may change errno
        printf("4. fopen failed: errno is %d\n", saved);
        printf("4. strerror(errno) is \"%s\"\n", strerror(saved));
        errno = saved;
        perror("4. perror says");
    } else {
        fclose(file);
    }
    return 0;
}
