// Chapter 26 example: NULL is a pointer that points to nothing. A
// function can accept NULL for a result the caller does not want, and
// must check for it before using the pointer.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o null exercises/26/05-null.c
// Run:     ./null

#include <stdio.h>

// Returns the number of words. When longest is not NULL, the length of
// the longest word is stored there.
size_t count_words(const char text[], size_t *longest) {
    size_t words = 0;
    size_t length = 0;
    size_t max_length = 0;

    for (size_t i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            length = 0;
        } else {
            if (length == 0) {
                words++;
            }
            length++;
            if (length > max_length) {
                max_length = length;
            }
        }
    }

    if (longest != NULL) {
        *longest = max_length;
    }
    return words;
}

int main(void) {
    const char text[] = "the quick brown fox jumped";
    size_t longest = 0;
    int *nowhere = NULL;

    printf("Words: %zu\n", count_words(text, NULL));

    size_t words = count_words(text, &longest);
    printf("Words: %zu, longest: %zu letters\n", words, longest);

    if (nowhere == NULL) {
        puts("nowhere points to nothing.");
    }
    return 0;
}
