// Homework 27, challenge -- solution.
//
// Each element qsort moves is a row of 12 chars. The pointer the
// comparison function receives points to the first char of a row, so
// it can be used as a string: const char *word_a = a. strcmp already
// returns negative, 0 or positive, so compare_alphabetical returns it.
// compare_by_length compares the lengths and falls back on strcmp.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_words(const char label[], char words[][12], size_t count) {
    printf("%s:", label);
    for (size_t i = 0; i < count; i++) {
        printf(" %s", words[i]);
    }
    printf("\n");
}

int compare_alphabetical(const void *a, const void *b) {
    const char *word_a = a;
    const char *word_b = b;
    return strcmp(word_a, word_b);
}

int compare_by_length(const void *a, const void *b) {
    const char *word_a = a;
    const char *word_b = b;
    size_t length_a = strlen(word_a);
    size_t length_b = strlen(word_b);
    if (length_a < length_b) {
        return -1;
    }
    if (length_a > length_b) {
        return 1;
    }
    return strcmp(word_a, word_b);
}

int main(void) {
    char words[7][12] = {"plum", "apple", "fig", "mango", "kiwi", "lemon", "pear"};
    size_t count = sizeof(words) / sizeof(words[0]);

    qsort(words, count, sizeof(words[0]), compare_alphabetical);
    print_words("Alphabetical", words, count);

    qsort(words, count, sizeof(words[0]), compare_by_length);
    print_words("By length", words, count);
    return 0;
}
