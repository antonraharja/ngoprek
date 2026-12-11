// Chapter 30 example: this program has a bug on purpose. copy_string
// forgets the + 1 for the '\0', so memcpy writes one byte past the end
// of the block. The program still prints the right text. Compile it with
// AddressSanitizer to see the bug.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -g -fsanitize=address -o heap-overflow exercises/30/01-heap-overflow.c
// Run:     ./heap-overflow

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Returns a new copy of text, or NULL. The caller must free it.
char *copy_string(const char *text) {
    size_t length = strlen(text);
    char *copy = malloc(length);            // BUG: no room for the '\0'
    if (copy != NULL) {
        memcpy(copy, text, length + 1);
    }
    return copy;
}

int main(void) {
    char *city = copy_string("Bandung");
    if (city == NULL) {
        puts("Not enough memory.");
        return 1;
    }

    printf("City: %s\n", city);
    free(city);
    return 0;
}
