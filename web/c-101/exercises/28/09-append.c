// Chapter 28 example: build a line piece by piece with snprintf at an
// offset. out + *len is where the next piece goes, size - *len is the
// room left.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o append exercises/28/09-append.c
// Run:     ./append

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

// Adds a space and word to out, which holds *len characters, and
// updates *len. Returns false, and leaves out as it was, when the
// word does not fit.
bool append_word(char *out, size_t size, size_t *len, const char *word) {
    int written = snprintf(out + *len, size - *len, " %s", word);
    if (written < 0 || (size_t) written >= size - *len) {
        out[*len] = '\0';               // cut off the partial word
        return false;
    }
    *len += written;
    return true;
}

int main(void) {
    const char *items[] = {"rope", "lamp", "map", "bread", "compass", "torch"};
    size_t count = sizeof(items) / sizeof(items[0]);
    char line[32] = "Bag:";
    size_t len = strlen(line);

    for (size_t i = 0; i < count; i++) {
        if (!append_word(line, sizeof(line), &len, items[i])) {
            printf("No room for %s\n", items[i]);
            break;
        }
    }
    printf("%s (%zu characters)\n", line, len);
    return 0;
}
