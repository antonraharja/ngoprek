// Chapter 31 example: qsort on an array of structs. Each element is a
// word and its count, so sorting moves both together. Highest count
// first; equal counts in alphabetical order.
// Compile: gcc -std=c17 -Wall -Wextra -pedantic -o qsort-structs exercises/31/08-qsort.c
// Run:     ./qsort-structs

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_count {
    char word[20];
    int count;
};

// Negative when a comes first, positive when b comes first, 0 when equal.
int compare_word_counts(const void *a, const void *b) {
    struct word_count left = *(const struct word_count *) a;
    struct word_count right = *(const struct word_count *) b;
    if (left.count > right.count) {
        return -1;
    }
    if (left.count < right.count) {
        return 1;
    }
    return strcmp(left.word, right.word);
}

void print_word_counts(const struct word_count entries[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%-6s %d\n", entries[i].word, entries[i].count);
    }
}

int main(void) {
    struct word_count words[6] = {
        {"night", 2},
        {"the", 5},
        {"cat", 2},
        {"and", 3},
        {"moon", 1},
        {"a", 3},
    };
    size_t count = sizeof(words) / sizeof(words[0]);

    qsort(words, count, sizeof(words[0]), compare_word_counts);
    print_word_counts(words, count);
    return 0;
}
